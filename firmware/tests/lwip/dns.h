#ifndef TEST_DNS_H
#define TEST_DNS_H
#include "stub.h"
typedef void (*dns_found_callback)(const char *name, const ip_addr_t *address, void *arg);
err_t dns_gethostbyname(const char *hostname, ip_addr_t *address,
                        dns_found_callback callback, void *arg);
#endif
