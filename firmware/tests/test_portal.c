#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "portal.h"
#include "lwip/stub.h"

static struct udp_pcb *dhcp;
static struct udp_pcb *dns;
static struct tcp_pcb *listener;
static uint8_t sent[1024];
static size_t sent_length;
static clock_config_t saved;

uint64_t time_us_64(void) { return 1000000; }
void cyw43_arch_enable_ap_mode(const char *ssid, const char *password, uint32_t auth)
{ (void)ssid; (void)password; (void)auth; }
void cyw43_arch_disable_ap_mode(void) {}
bool config_save(const clock_config_t *config) { saved = *config; return true; }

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
struct udp_pcb *udp_new(void) { return calloc(1, sizeof(struct udp_pcb)); }
err_t udp_bind(struct udp_pcb *pcb, const ip_addr_t *address, u16_t port)
{
    (void)address;
    pcb->port = port;
    if (port == 67) dhcp = pcb; else if (port == 53) dns = pcb;
    return ERR_OK;
}
void udp_recv(struct udp_pcb *pcb, udp_recv_fn callback, void *arg)
{ (void)arg; pcb->receive = callback; }
err_t udp_sendto(struct udp_pcb *pcb, struct pbuf *p, const ip_addr_t *address, u16_t port)
{
    (void)pcb; (void)address; (void)port;
    assert(p->tot_len <= sizeof(sent));
    sent_length = p->tot_len;
    memcpy(sent, p->payload, sent_length);
    return ERR_OK;
}
void udp_remove(struct udp_pcb *pcb) { free(pcb); }
struct tcp_pcb *tcp_new(void) { return calloc(1, sizeof(struct tcp_pcb)); }
err_t tcp_bind(struct tcp_pcb *pcb, const ip_addr_t *address, u16_t port)
{ (void)pcb; (void)address; (void)port; return ERR_OK; }
struct tcp_pcb *tcp_listen(struct tcp_pcb *pcb) { listener = pcb; return pcb; }
void tcp_accept(struct tcp_pcb *pcb, tcp_accept_fn callback) { pcb->accept = callback; }
void tcp_arg(struct tcp_pcb *pcb, void *arg) { pcb->arg = arg; }
void tcp_recv(struct tcp_pcb *pcb, tcp_recv_fn callback) { pcb->receive = callback; }
void tcp_err(struct tcp_pcb *pcb, tcp_err_fn callback) { pcb->error = callback; }
void tcp_poll(struct tcp_pcb *pcb, tcp_poll_fn callback, uint8_t interval)
{ (void)interval; pcb->poll = callback; }
void tcp_recved(struct tcp_pcb *pcb, u16_t length) { (void)pcb; (void)length; }
err_t tcp_write(struct tcp_pcb *pcb, const void *data, u16_t length, uint8_t flags)
{
    (void)flags;
    if (length > sizeof(pcb->output) - pcb->output_length - 1) return ERR_MEM;
    memcpy(pcb->output + pcb->output_length, data, length);
    pcb->output_length += length;
    pcb->output[pcb->output_length] = '\0';
    return ERR_OK;
}
err_t tcp_output(struct tcp_pcb *pcb) { (void)pcb; return ERR_OK; }
err_t tcp_close(struct tcp_pcb *pcb) { pcb->closed = 1; return ERR_OK; }
void tcp_abort(struct tcp_pcb *pcb) { pcb->closed = 1; }

static struct pbuf *packet(const void *data, size_t length)
{
    assert(length <= UINT16_MAX);
    struct pbuf *p = pbuf_alloc(0, (u16_t)length, 0);
    pbuf_take(p, data, (u16_t)length);
    return p;
}

static void test_dhcp_dns(void)
{
    uint8_t request[244] = {0};
    request[0] = 1; request[1] = 1; request[2] = 6;
    request[28] = 1;
    memcpy(request + 236, "\x63\x82\x53\x63", 4);
    request[240] = 53; request[241] = 1; request[242] = 1; request[243] = 255;
    ip_addr_t source = {0};
    dhcp->receive(NULL, dhcp, packet(request, sizeof(request)), &source, 68);
    assert(sent_length >= 244 && sent[0] == 2 && sent[16] == 192 && sent[19] == 100);
    assert(sent[240] == 53 && sent[242] == 2);
    request[242] = 3;
    dhcp->receive(NULL, dhcp, packet(request, sizeof(request)), &source, 68);
    assert(sent[242] == 5);
    uint8_t wrong_request[250];
    memcpy(wrong_request, request, 243);
    wrong_request[243] = 50; wrong_request[244] = 4;
    wrong_request[245] = 192; wrong_request[246] = 168;
    wrong_request[247] = 4; wrong_request[248] = 200; wrong_request[249] = 255;
    dhcp->receive(NULL, dhcp, packet(wrong_request, sizeof(wrong_request)), &source, 68);
    assert(sent[242] == 6 && sent[16] == 0);

    uint8_t query[] = {0x12, 0x34, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0,
                       3, 'f', 'o', 'o', 3, 'c', 'o', 'm', 0, 0, 1, 0, 1};
    dns->receive(NULL, dns, packet(query, sizeof(query)), &source, 5000);
    assert(sent[0] == 0x12 && sent[1] == 0x34 && sent[7] == 1);
    assert(sent[sent_length - 4] == 192 && sent[sent_length - 1] == 1);
}

static void test_http(void)
{
    struct tcp_pcb *client = tcp_new();
    assert(listener->accept(NULL, client, ERR_OK) == ERR_OK);
    const char *get = "GET / HTTP/1.1\r\nHost: clock\r\n\r\n";
    assert(client->receive(client->arg, client, packet(get, strlen(get)), ERR_OK) == ERR_OK);
    assert(client->closed && strstr(client->output, "Clockwork setup"));
    assert(strstr(client->output, "name=\"ntp1\" value=\"ntp-01.jeffgeerling.com\""));
    assert(strstr(client->output, "name=\"ntp2\" value=\"time.nist.gov\""));
    assert(strstr(client->output, "name=\"ntp3\" value=\"pool.ntp.org\""));
    free(client);

    client = tcp_new();
    assert(listener->accept(NULL, client, ERR_OK) == ERR_OK);
    const char *body = "ssid=wifi&password=12345678&ntp1=ntp-01.jeffgeerling.com&"
                       "ntp2=time.nist.gov&ntp3=pool.ntp.org&offset=-60";
    char header[128];
    int n = snprintf(header, sizeof(header), "POST /save HTTP/1.1\r\ncontent-length: %u\r\n\r\n",
                     (unsigned)strlen(body));
    assert(n > 0);
    assert(client->receive(client->arg, client, packet(header, (size_t)n), ERR_OK) == ERR_OK);
    assert(!client->closed);
    assert(client->receive(client->arg, client, packet(body, strlen(body)), ERR_OK) == ERR_OK);
    assert(client->closed && strstr(client->output, "200 OK"));
    clock_config_t result;
    assert(portal_take_config(&result));
    assert(strcmp(result.ssid, "wifi") == 0 && result.utc_offset_minutes == -60);
    assert(strcmp(saved.ntp[0], "ntp-01.jeffgeerling.com") == 0);
    assert(strcmp(saved.ntp[1], "time.nist.gov") == 0);
    assert(strcmp(saved.ntp[2], "pool.ntp.org") == 0);
    free(client);
}

int main(void)
{
    assert(portal_start());
    test_dhcp_dns();
    test_http();
    portal_stop();
    free(listener);
    puts("Portal tests passed.");
    return 0;
}
