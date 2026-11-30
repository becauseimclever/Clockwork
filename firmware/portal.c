#include "portal.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lwip/ip4_addr.h"
#include "lwip/pbuf.h"
#include "lwip/tcp.h"
#include "lwip/udp.h"
#include "pico/cyw43_arch.h"
#include "pico/time.h"

#define REQUEST_LIMIT 2048u
#define DHCP_PACKET_LIMIT 576u
#define DNS_PACKET_LIMIT 512u
#define LEASE_COUNT 8u

static struct udp_pcb *dhcp_pcb;
static struct udp_pcb *dns_pcb;
static struct tcp_pcb *http_pcb;
static clock_config_t pending_config;
static bool config_pending;
static unsigned http_connections;

typedef struct {
    uint8_t mac[6];
    uint64_t expires;
} lease_t;

static lease_t leases[LEASE_COUNT];

typedef struct {
    size_t length;
    char request[REQUEST_LIMIT + 1];
} http_connection_t;

static const char form[] =
    "<!doctype html><html><head><meta name=\"viewport\" content=\"width=device-width\">"
    "<title>Clockwork setup</title></head><body><h1>Clockwork setup</h1>"
    "<p>This open network is not encrypted. Anyone nearby can submit settings.</p>"
    "<form method=\"post\" action=\"/save\">"
    "<label>Wi-Fi network <input name=\"ssid\" maxlength=\"32\" required></label><br>"
    "<label>Wi-Fi password <input name=\"password\" type=\"password\" maxlength=\"63\"></label>"
    "<p>Leave the password empty for an open Wi-Fi network.</p>"
    "<label>NTP server 1 <input name=\"ntp1\" value=\"ntp-01.jeffgeerling.com\" maxlength=\"63\" required></label><br>"
    "<label>NTP server 2 <input name=\"ntp2\" value=\"time.nist.gov\" maxlength=\"63\"></label><br>"
    "<label>NTP server 3 <input name=\"ntp3\" value=\"pool.ntp.org\" maxlength=\"63\"></label><br>"
    "<label>UTC offset in minutes <input name=\"offset\" type=\"number\" min=\"-720\" "
    "max=\"840\" value=\"0\" required></label>"
    "<p>This is a fixed offset; daylight saving changes must be entered manually.</p>"
    "<button>Save and connect</button></form></body></html>";

static int lease_for(const uint8_t *mac)
{
    uint64_t now = time_us_64();
    int available = -1;
    for (unsigned i = 0; i < LEASE_COUNT; ++i) {
        if (leases[i].expires > now && memcmp(leases[i].mac, mac, 6) == 0) {
            leases[i].expires = now + 3600000000ULL;
            return (int)i;
        }
        if (leases[i].expires <= now && available < 0) available = (int)i;
    }
    if (available >= 0) {
        memcpy(leases[available].mac, mac, 6);
    }
    if (available >= 0) leases[available].expires = now + 3600000000ULL;
    return available;
}

static void dhcp_receive(void *arg, struct udp_pcb *pcb, struct pbuf *p,
                         const ip_addr_t *address, u16_t port)
{
    (void)arg; (void)address; (void)port;
    uint8_t packet[DHCP_PACKET_LIMIT];
    if (p->tot_len < 240 || p->tot_len > sizeof(packet)) {
        pbuf_free(p); return;
    }
    size_t length = p->tot_len;
    pbuf_copy_partial(p, packet, (u16_t)length, 0);
    pbuf_free(p);
    if (packet[0] != 1 || packet[1] != 1 || packet[2] != 6 ||
        memcmp(packet + 236, "\x63\x82\x53\x63", 4) != 0) return;
    uint8_t type = 0;
    const uint8_t *requested = NULL;
    const uint8_t *server = NULL;
    for (size_t i = 240; i < length;) {
        uint8_t option = packet[i++];
        if (option == 255) break;
        if (option == 0) continue;
        if (i >= length) return;
        size_t n = packet[i++];
        if (n > length - i) return;
        if (option == 53 && n == 1) type = packet[i];
        if (option == 50 && n == 4) requested = packet + i;
        if (option == 54 && n == 4) server = packet + i;
        i += n;
    }
    if (type != 1 && type != 3) return;
    static const uint8_t gateway[4] = {192, 168, 4, 1};
    if (server && memcmp(server, gateway, 4) != 0) return;
    int lease = lease_for(packet + 28);
    if (lease < 0) return;
    uint8_t assigned[4] = {192, 168, 4, (uint8_t)(100 + lease)};
    bool nak = type == 3 &&
        ((requested && memcmp(requested, assigned, 4) != 0) ||
         (packet[12] != 0 && memcmp(packet + 12, assigned, 4) != 0));

    uint8_t reply[300] = {0};
    reply[0] = 2; reply[1] = 1; reply[2] = 6;
    memcpy(reply + 4, packet + 4, 4);
    memcpy(reply + 10, packet + 10, 2);
    if (!nak) memcpy(reply + 16, assigned, 4);
    memcpy(reply + 20, gateway, 4);
    memcpy(reply + 28, packet + 28, 16);
    memcpy(reply + 236, "\x63\x82\x53\x63", 4);
    size_t i = 240;
    reply[i++] = 53; reply[i++] = 1; reply[i++] = nak ? 6 : (type == 1 ? 2 : 5);
    reply[i++] = 54; reply[i++] = 4; memcpy(reply + i, gateway, 4); i += 4;
    if (!nak) {
        reply[i++] = 51; reply[i++] = 4;
        reply[i++] = 0; reply[i++] = 0; reply[i++] = 0x0e; reply[i++] = 0x10;
        reply[i++] = 1; reply[i++] = 4;
        reply[i++] = 255; reply[i++] = 255; reply[i++] = 255; reply[i++] = 0;
        reply[i++] = 3; reply[i++] = 4; memcpy(reply + i, gateway, 4); i += 4;
        reply[i++] = 6; reply[i++] = 4; memcpy(reply + i, gateway, 4); i += 4;
    }
    reply[i++] = 255;
    struct pbuf *out = pbuf_alloc(PBUF_TRANSPORT, (u16_t)i, PBUF_RAM);
    if (out) {
        if (pbuf_take(out, reply, (u16_t)i) == ERR_OK) {
            ip_addr_t broadcast;
            IP_ADDR4(&broadcast, 255, 255, 255, 255);
            err_t error = udp_sendto(pcb, out, &broadcast, 68);
            if (error != ERR_OK) printf("DHCP send failed: %d\n", error);
        }
        pbuf_free(out);
    }
}

static void dns_receive(void *arg, struct udp_pcb *pcb, struct pbuf *p,
                        const ip_addr_t *address, u16_t port)
{
    (void)arg;
    uint8_t packet[DNS_PACKET_LIMIT];
    if (p->tot_len < 17 || p->tot_len > sizeof(packet) - 16) {
        pbuf_free(p); return;
    }
    size_t length = p->tot_len;
    pbuf_copy_partial(p, packet, (u16_t)length, 0);
    pbuf_free(p);
    if ((packet[2] & 0x80) || packet[4] != 0 || packet[5] != 1) return;
    size_t i = 12;
    while (i < length && packet[i] != 0) {
        size_t label = packet[i++];
        if (label > 63 || label > length - i) return;
        i += label;
    }
    if (i + 5 > length) return;
    ++i;
    bool ipv4 = packet[i] == 0 && packet[i + 1] == 1 &&
                packet[i + 2] == 0 && packet[i + 3] == 1;
    i += 4;
    packet[2] = 0x81; packet[3] = 0x80;
    packet[6] = 0; packet[7] = ipv4 ? 1 : 0;
    packet[8] = packet[9] = packet[10] = packet[11] = 0;
    if (ipv4) {
        static const uint8_t answer[] = {
            0xc0, 0x0c, 0, 1, 0, 1, 0, 0, 0, 30, 0, 4, 192, 168, 4, 1
        };
        memcpy(packet + i, answer, sizeof(answer));
        i += sizeof(answer);
    }
    struct pbuf *out = pbuf_alloc(PBUF_TRANSPORT, (u16_t)i, PBUF_RAM);
    if (out) {
        if (pbuf_take(out, packet, (u16_t)i) == ERR_OK) {
            err_t error = udp_sendto(pcb, out, address, port);
            if (error != ERR_OK) printf("DNS send failed: %d\n", error);
        }
        pbuf_free(out);
    }
}

static void http_error(void *arg, err_t error)
{
    (void)error;
    if (arg && http_connections) --http_connections;
    free(arg);
}

static err_t http_close(struct tcp_pcb *pcb, http_connection_t *connection)
{
    tcp_arg(pcb, NULL);
    tcp_recv(pcb, NULL);
    tcp_err(pcb, NULL);
    tcp_poll(pcb, NULL, 0);
    if (http_connections) --http_connections;
    free(connection);
    if (tcp_close(pcb) != ERR_OK) {
        tcp_abort(pcb);
        return ERR_ABRT;
    }
    return ERR_OK;
}

static err_t http_reply(struct tcp_pcb *pcb, http_connection_t *connection,
                        const char *status, const char *body)
{
    char header[256];
    size_t body_length = strlen(body);
    int n = snprintf(header, sizeof(header),
                     "HTTP/1.1 %s\r\nContent-Type: text/html; charset=utf-8\r\n"
                     "Content-Length: %u\r\nCache-Control: no-store\r\n"
                     "Connection: close\r\n\r\n", status, (unsigned)body_length);
    if (n <= 0 || (size_t)n >= sizeof(header) ||
        tcp_write(pcb, header, (u16_t)n, TCP_WRITE_FLAG_COPY) != ERR_OK ||
        tcp_write(pcb, body, (u16_t)body_length, TCP_WRITE_FLAG_COPY) != ERR_OK ||
        tcp_output(pcb) != ERR_OK) {
        printf("HTTP response failed.\n");
    }
    return http_close(pcb, connection);
}

static err_t http_poll(void *arg, struct tcp_pcb *pcb)
{
    return http_close(pcb, arg);
}

static bool http_body_length(const char *request, const char *end, size_t *result)
{
    const char *line = strstr(request, "\r\n");
    bool found = false;
    if (!line || line >= end) return false;
    line += 2;
    while (line < end) {
        const char *line_end = strstr(line, "\r\n");
        if (!line_end || line_end > end) return false;
        static const char name[] = "content-length:";
        size_t name_length = sizeof(name) - 1;
        if ((size_t)(line_end - line) >= name_length) {
            size_t i = 0;
            while (i < name_length && tolower((unsigned char)line[i]) == name[i]) ++i;
            if (i == name_length) {
                if (found) return false;
                const char *p = line + name_length;
                while (p < line_end && (*p == ' ' || *p == '\t')) ++p;
                if (p == line_end || !isdigit((unsigned char)*p)) return false;
                size_t value = 0;
                while (p < line_end && isdigit((unsigned char)*p)) {
                    if (value > REQUEST_LIMIT / 10u) return false;
                    value = value * 10u + (size_t)(*p++ - '0');
                    if (value > REQUEST_LIMIT) return false;
                }
                while (p < line_end && (*p == ' ' || *p == '\t')) ++p;
                if (p != line_end) return false;
                *result = value;
                found = true;
            }
        }
        line = line_end + 2;
    }
    return found;
}

static err_t http_receive(void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t error)
{
    http_connection_t *connection = arg;
    if (error != ERR_OK || p == NULL) {
        if (p) pbuf_free(p);
        return http_close(pcb, connection);
    }
    if (p->tot_len > REQUEST_LIMIT - connection->length) {
        pbuf_free(p);
        return http_reply(pcb, connection, "413 Payload Too Large", "Request too large.");
    }
    tcp_recved(pcb, p->tot_len);
    connection->length += pbuf_copy_partial(p, connection->request + connection->length,
                                           p->tot_len, 0);
    pbuf_free(p);
    connection->request[connection->length] = '\0';
    char *end = strstr(connection->request, "\r\n\r\n");
    if (!end) return ERR_OK;
    size_t header_length = (size_t)(end + 4 - connection->request);
    if (strncmp(connection->request, "GET ", 4) == 0) {
        return http_reply(pcb, connection, "200 OK", form);
    }
    if (strncmp(connection->request, "POST /save ", 11) != 0) {
        return http_reply(pcb, connection, "400 Bad Request", "Unsupported request.");
    }
    size_t body_length;
    if (!http_body_length(connection->request, end, &body_length) ||
        body_length > REQUEST_LIMIT - header_length) {
        return http_reply(pcb, connection, "400 Bad Request", "Invalid request length.");
    }
    if (connection->length - header_length < body_length) return ERR_OK;
    clock_config_t parsed;
    if (!config_parse_form(connection->request + header_length, body_length, &parsed)) {
        return http_reply(pcb, connection, "400 Bad Request", "Invalid settings. Return and try again.");
    }
    if (!config_save(&parsed)) {
        return http_reply(pcb, connection, "500 Internal Server Error",
                          "Could not save settings. Check the USB serial log.");
    }
    pending_config = parsed;
    config_pending = true;
    return http_reply(pcb, connection, "200 OK", "Settings received. The clock will restart.");
}

static err_t http_accept(void *arg, struct tcp_pcb *pcb, err_t error)
{
    (void)arg;
    if (error != ERR_OK || pcb == NULL) return ERR_VAL;
    if (http_connections >= 4) {
        tcp_abort(pcb);
        return ERR_ABRT;
    }
    http_connection_t *connection = calloc(1, sizeof(*connection));
    if (!connection) {
        tcp_abort(pcb);
        return ERR_ABRT;
    }
    ++http_connections;
    tcp_arg(pcb, connection);
    tcp_recv(pcb, http_receive);
    tcp_err(pcb, http_error);
    tcp_poll(pcb, http_poll, 20);
    return ERR_OK;
}

bool portal_start(void)
{
    memset(leases, 0, sizeof(leases));
    config_pending = false;
    cyw43_arch_enable_ap_mode("Clockwork Setup", NULL, CYW43_AUTH_OPEN);
    dhcp_pcb = udp_new();
    dns_pcb = udp_new();
    http_pcb = tcp_new();
    if (!dhcp_pcb || !dns_pcb || !http_pcb) goto fail;
    ip_set_option(dhcp_pcb, SOF_BROADCAST);
    if (udp_bind(dhcp_pcb, IP_ADDR_ANY, 67) != ERR_OK ||
        udp_bind(dns_pcb, IP_ADDR_ANY, 53) != ERR_OK ||
        tcp_bind(http_pcb, IP_ADDR_ANY, 80) != ERR_OK) goto fail;
    udp_recv(dhcp_pcb, dhcp_receive, NULL);
    udp_recv(dns_pcb, dns_receive, NULL);
    struct tcp_pcb *listener = tcp_listen(http_pcb);
    if (!listener) goto fail;
    http_pcb = listener;
    tcp_accept(http_pcb, http_accept);
    printf("Setup AP active at http://192.168.4.1/\n");
    return true;
fail:
    printf("Could not start setup portal.\n");
    portal_stop();
    return false;
}

void portal_stop(void)
{
    if (dhcp_pcb) { udp_remove(dhcp_pcb); dhcp_pcb = NULL; }
    if (dns_pcb) { udp_remove(dns_pcb); dns_pcb = NULL; }
    if (http_pcb) { tcp_close(http_pcb); http_pcb = NULL; }
    cyw43_arch_disable_ap_mode();
}

bool portal_take_config(clock_config_t *config)
{
    if (!config_pending || !config) return false;
    *config = pending_config;
    config_pending = false;
    return true;
}
