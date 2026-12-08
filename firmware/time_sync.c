#include "time_sync.h"

#include <stdio.h>
#include <string.h>

#include "lwip/dns.h"
#include "lwip/pbuf.h"
#include "lwip/udp.h"
#include "pico/rand.h"
#include "pico/time.h"

#define NTP_PORT 123
#define NTP_TIMEOUT_US 15000000ULL
#define NTP_UPDATE_US 3600000000ULL

static struct udp_pcb *client;
static const clock_config_t *settings;
static unsigned server_index;
static uint32_t generation;
typedef enum { IDLE, RESOLVING, AWAITING_REPLY } ntp_state_t;
static ntp_state_t state;
static bool synchronized;
static uint32_t sync_revision;
static uint64_t deadline;
static uint64_t sync_monotonic_us;
static int64_t sync_unix_us;
static uint64_t request_sent_us;
static ip_addr_t server_address;
static uint8_t nonce[8];

static uint32_t read_be32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

static int64_t timestamp_us(const uint8_t *p)
{
    uint32_t seconds = read_be32(p);
    uint32_t fraction = read_be32(p + 4);
    if (seconds == 0 && fraction == 0) return 0;
    uint64_t unix_seconds = seconds >= 2208988800u
        ? (uint64_t)seconds - 2208988800u
        : (uint64_t)seconds + 2085978496u;
    return (int64_t)(unix_seconds * 1000000u +
                     (((uint64_t)fraction * 1000000u) >> 32));
}

static void advance_server(void)
{
    for (unsigned i = 0; i < 3; ++i) {
        server_index = (server_index + 1u) % 3u;
        if (settings->ntp[server_index][0] != '\0') return;
    }
}

static void retry_later(const char *message)
{
    printf("NTP: %s\n", message);
    state = IDLE;
    ++generation;
    advance_server();
    deadline = time_us_64() + NTP_TIMEOUT_US;
}

static void receive_ntp(void *arg, struct udp_pcb *pcb, struct pbuf *p,
                        const ip_addr_t *address, u16_t port)
{
    (void)arg; (void)pcb;
    uint8_t response[48];
    bool valid = state == AWAITING_REPLY && port == NTP_PORT && ip_addr_eq(address, &server_address) &&
                 p->tot_len >= sizeof(response);
    if (valid) pbuf_copy_partial(p, response, sizeof(response), 0);
    pbuf_free(p);
    if (!valid) return;
    unsigned leap = response[0] >> 6;
    unsigned version = (response[0] >> 3) & 7u;
    unsigned mode = response[0] & 7u;
    if (leap == 3 || version < 3 || version > 4 || mode != 4 ||
        response[1] == 0 || response[1] > 15 ||
        memcmp(response + 24, nonce, sizeof(nonce)) != 0) {
        printf("NTP: rejected invalid response.\n");
        return;
    }
    int64_t received = timestamp_us(response + 32);
    int64_t transmitted = timestamp_us(response + 40);
    if (received < 1704067200000000LL || transmitted < received) {
        printf("NTP: rejected implausible time.\n");
        return;
    }
    uint64_t received_at = time_us_64();
    uint64_t elapsed = received_at - request_sent_us;
    uint64_t processing = (uint64_t)(transmitted - received);
    if (processing > elapsed + 1000000u) {
        printf("NTP: rejected inconsistent server timestamps.\n");
        return;
    }
    uint64_t transit = processing < elapsed ? elapsed - processing : 0;
    sync_monotonic_us = received_at;
    sync_unix_us = transmitted + (int64_t)(transit / 2);
    synchronized = true;
    ++sync_revision;
    state = IDLE;
    ++generation;
    deadline = sync_monotonic_us + NTP_UPDATE_US;
    printf("NTP synchronization received.\n");
}

static void send_request(const ip_addr_t *address)
{
    server_address = *address;
    uint8_t request[48] = {0};
    request[0] = 0x23;
    uint64_t seconds = synchronized
        ? (uint64_t)((sync_unix_us + (int64_t)(time_us_64() - sync_monotonic_us)) / 1000000)
        : 1704067200u;
    uint32_t ntp_seconds = (uint32_t)(seconds + 2208988800u);
    uint32_t random_fraction = (uint32_t)get_rand_64();
    nonce[0] = (uint8_t)(ntp_seconds >> 24);
    nonce[1] = (uint8_t)(ntp_seconds >> 16);
    nonce[2] = (uint8_t)(ntp_seconds >> 8);
    nonce[3] = (uint8_t)ntp_seconds;
    nonce[4] = (uint8_t)(random_fraction >> 24);
    nonce[5] = (uint8_t)(random_fraction >> 16);
    nonce[6] = (uint8_t)(random_fraction >> 8);
    nonce[7] = (uint8_t)random_fraction;
    memcpy(request + 40, nonce, sizeof(nonce));
    struct pbuf *packet = pbuf_alloc(PBUF_TRANSPORT, sizeof(request), PBUF_RAM);
    if (!packet) {
        retry_later("out of memory");
        return;
    }
    err_t error = pbuf_take(packet, request, sizeof(request));
    request_sent_us = time_us_64();
    if (error == ERR_OK) error = udp_sendto(client, packet, address, NTP_PORT);
    pbuf_free(packet);
    if (error != ERR_OK) {
        retry_later("request could not be sent");
        return;
    }
    state = AWAITING_REPLY;
    deadline = time_us_64() + NTP_TIMEOUT_US;
}

static void dns_result(const char *name, const ip_addr_t *address, void *arg)
{
    (void)name;
    if (!client || state != RESOLVING || (uint32_t)(uintptr_t)arg != generation) return;
    if (!address) {
        retry_later("server name could not be resolved");
    } else {
        send_request(address);
    }
}

void time_sync_start(const clock_config_t *config)
{
    settings = config;
    server_index = 0;
    ++generation;
    client = udp_new();
    if (!client || udp_bind(client, IP_ADDR_ANY, 0) != ERR_OK) {
        printf("NTP: could not initialize UDP client.\n");
        if (client) udp_remove(client);
        client = NULL;
        return;
    }
    udp_recv(client, receive_ntp, NULL);
    deadline = time_us_64();
    state = IDLE;
}

void time_sync_stop(void)
{
    ++generation;
    state = IDLE;
    if (client) udp_remove(client);
    client = NULL;
}

void time_sync_poll(void)
{
    if (!client || time_us_64() < deadline) return;
    if (state != IDLE) {
        retry_later(state == RESOLVING ? "DNS lookup timed out" : "server did not respond");
        return;
    }
    ip_addr_t address;
    ++generation;
    err_t error = dns_gethostbyname(settings->ntp[server_index], &address,
                                    dns_result, (void *)(uintptr_t)generation);
    if (error == ERR_OK) {
        send_request(&address);
    } else if (error == ERR_INPROGRESS) {
        state = RESOLVING;
        deadline = time_us_64() + NTP_TIMEOUT_US;
    } else {
        retry_later("server name could not be resolved");
    }
}

bool time_sync_unix_us(int64_t *result)
{
    if (!synchronized || result == NULL) return false;
    *result = sync_unix_us + (int64_t)(time_us_64() - sync_monotonic_us);
    return true;
}

uint32_t time_sync_revision(void)
{
    return sync_revision;
}
