#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "time_sync.h"
#include "lwip/dns.h"

static uint64_t now;
static struct udp_pcb *client;
static uint8_t request[48];
static ip_addr_t expected_address = {0x12345678};
static dns_found_callback dns_callback;
static void *dns_arg;
static bool defer_dns;
static const char *last_hostname;

uint64_t time_us_64(void) { return now; }
uint64_t get_rand_64(void) { return 0x1122334455667788ULL; }
struct pbuf *pbuf_alloc(int layer, u16_t length, int type)
{
    (void)layer; (void)type;
    struct pbuf *p = malloc(sizeof(*p));
    assert(p);
    p->payload = malloc(length);
    assert(p->payload);
    p->tot_len = length;
    return p;
}
u16_t pbuf_copy_partial(const struct pbuf *p, void *target, u16_t length, u16_t offset)
{ memcpy(target, (const uint8_t *)p->payload + offset, length); return length; }
err_t pbuf_take(struct pbuf *p, const void *source, u16_t length)
{ memcpy(p->payload, source, length); return ERR_OK; }
void pbuf_free(struct pbuf *p) { free(p->payload); free(p); }
struct udp_pcb *udp_new(void) { client = calloc(1, sizeof(*client)); return client; }
err_t udp_bind(struct udp_pcb *pcb, const ip_addr_t *address, u16_t port)
{ (void)pcb; (void)address; (void)port; return ERR_OK; }
void udp_recv(struct udp_pcb *pcb, udp_recv_fn callback, void *arg)
{ (void)arg; pcb->receive = callback; }
err_t udp_sendto(struct udp_pcb *pcb, struct pbuf *p, const ip_addr_t *address, u16_t port)
{
    (void)pcb;
    assert(port == 123 && address->addr == expected_address.addr && p->tot_len == 48);
    memcpy(request, p->payload, 48);
    return ERR_OK;
}
void udp_remove(struct udp_pcb *pcb) { free(pcb); client = NULL; }
err_t dns_gethostbyname(const char *hostname, ip_addr_t *address,
                        dns_found_callback callback, void *arg)
{
    last_hostname = hostname;
    if (defer_dns) {
        dns_callback = callback; dns_arg = arg;
        return ERR_INPROGRESS;
    }
    *address = expected_address;
    return ERR_OK;
}

static void deliver(uint8_t *response, const ip_addr_t *source)
{
    struct pbuf *p = pbuf_alloc(0, 48, 0);
    pbuf_take(p, response, 48);
    client->receive(NULL, client, p, source, 123);
}

int main(void)
{
    clock_config_t config = {0};
    memcpy(config.ntp[0], "time.example", 13);
    time_sync_start(&config);
    time_sync_poll();
    assert(request[0] == 0x23);

    uint8_t response[48] = {0};
    response[0] = 0x24;
    response[1] = 1;
    memcpy(response + 24, request + 40, 8);
    /* NTP 2024-01-01 00:00:00.5 UTC. */
    uint32_t timestamp = 1704067200u + 2208988800u;
    response[40] = (uint8_t)(timestamp >> 24);
    response[41] = (uint8_t)(timestamp >> 16);
    response[42] = (uint8_t)(timestamp >> 8);
    response[43] = (uint8_t)timestamp;
    response[44] = 0x80;
    memcpy(response + 32, response + 40, 8);
    int64_t actual;
    ip_addr_t wrong_address = {9};
    deliver(response, &wrong_address);
    assert(!time_sync_unix_us(&actual));
    response[1] = 16;
    deliver(response, &expected_address);
    assert(!time_sync_unix_us(&actual));
    assert(time_sync_revision() == 0);
    response[1] = 1;
    response[24] ^= 1;
    deliver(response, &expected_address);
    assert(!time_sync_unix_us(&actual));
    response[24] ^= 1;
    now += 200000;
    deliver(response, &expected_address);
    assert(time_sync_unix_us(&actual) && actual == 1704067200600000LL);
    assert(time_sync_revision() == 1);
    now += 1000000;
    assert(time_sync_unix_us(&actual) && actual == 1704067201600000LL);
    time_sync_stop();

    memcpy(config.ntp[1], "backup.example", 15);
    time_sync_start(&config);
    time_sync_poll();
    assert(strcmp(last_hostname, "time.example") == 0);
    now += 15000000;
    time_sync_poll();
    now += 15000000;
    time_sync_poll();
    assert(strcmp(last_hostname, "backup.example") == 0);
    memcpy(response + 24, request + 40, 8);
    response[40] = 0; response[41] = 0; response[42] = 0; response[43] = 1;
    response[44] = 0;
    memcpy(response + 32, response + 40, 8);
    deliver(response, &expected_address);
    assert(time_sync_unix_us(&actual) && actual == 2085978497000000LL);
    assert(time_sync_revision() == 2);
    time_sync_stop();

    defer_dns = true;
    time_sync_start(&config);
    time_sync_poll();
    assert(dns_callback);
    time_sync_stop();
    dns_callback("time.example", &expected_address, dns_arg);
    puts("NTP tests passed.");
    return 0;
}
