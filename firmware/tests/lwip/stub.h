#ifndef TEST_LWIP_STUB_H
#define TEST_LWIP_STUB_H

#include <stddef.h>
#include <stdint.h>

typedef uint16_t u16_t;
typedef int err_t;
typedef struct { uint32_t addr; } ip_addr_t;
typedef struct pbuf { u16_t tot_len; void *payload; } pbuf_t;
struct udp_pcb;
struct tcp_pcb;
typedef void (*udp_recv_fn)(void *, struct udp_pcb *, struct pbuf *, const ip_addr_t *, u16_t);
typedef err_t (*tcp_recv_fn)(void *, struct tcp_pcb *, struct pbuf *, err_t);
typedef void (*tcp_err_fn)(void *, err_t);
typedef err_t (*tcp_accept_fn)(void *, struct tcp_pcb *, err_t);
typedef err_t (*tcp_poll_fn)(void *, struct tcp_pcb *);

struct udp_pcb { u16_t port; udp_recv_fn receive; };
struct tcp_pcb {
    void *arg;
    tcp_recv_fn receive;
    tcp_err_fn error;
    tcp_accept_fn accept;
    tcp_poll_fn poll;
    char output[4096];
    size_t output_length;
    int closed;
};

#define ERR_OK 0
#define ERR_MEM -1
#define ERR_VAL -2
#define ERR_ABRT -3
#define ERR_INPROGRESS -4
#define SOF_BROADCAST 1
#define TCP_WRITE_FLAG_COPY 1
#define PBUF_TRANSPORT 0
#define PBUF_RAM 0
#define IP_ADDR_ANY ((const ip_addr_t *)0)
#define IP_ADDR4(dst, a, b, c, d) ((dst)->addr = ((uint32_t)(a)<<24)|((uint32_t)(b)<<16)|((uint32_t)(c)<<8)|(d))
#define ip_set_option(pcb, option) ((void)(pcb), (void)(option))
#define ip_addr_eq(a, b) ((a)->addr == (b)->addr)

struct pbuf *pbuf_alloc(int layer, u16_t length, int type);
u16_t pbuf_copy_partial(const struct pbuf *p, void *target, u16_t length, u16_t offset);
err_t pbuf_take(struct pbuf *p, const void *source, u16_t length);
void pbuf_free(struct pbuf *p);
struct udp_pcb *udp_new(void);
err_t udp_bind(struct udp_pcb *pcb, const ip_addr_t *address, u16_t port);
void udp_recv(struct udp_pcb *pcb, udp_recv_fn callback, void *arg);
err_t udp_sendto(struct udp_pcb *pcb, struct pbuf *p, const ip_addr_t *address, u16_t port);
void udp_remove(struct udp_pcb *pcb);
struct tcp_pcb *tcp_new(void);
err_t tcp_bind(struct tcp_pcb *pcb, const ip_addr_t *address, u16_t port);
struct tcp_pcb *tcp_listen(struct tcp_pcb *pcb);
void tcp_accept(struct tcp_pcb *pcb, tcp_accept_fn callback);
void tcp_arg(struct tcp_pcb *pcb, void *arg);
void tcp_recv(struct tcp_pcb *pcb, tcp_recv_fn callback);
void tcp_err(struct tcp_pcb *pcb, tcp_err_fn callback);
void tcp_poll(struct tcp_pcb *pcb, tcp_poll_fn callback, uint8_t interval);
void tcp_recved(struct tcp_pcb *pcb, u16_t length);
err_t tcp_write(struct tcp_pcb *pcb, const void *data, u16_t length, uint8_t flags);
err_t tcp_output(struct tcp_pcb *pcb);
err_t tcp_close(struct tcp_pcb *pcb);
void tcp_abort(struct tcp_pcb *pcb);

#endif
