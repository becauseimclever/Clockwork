#ifndef TEST_CYW43_ARCH_H
#define TEST_CYW43_ARCH_H
#include <stdint.h>
#define CYW43_AUTH_OPEN 0
void cyw43_arch_enable_ap_mode(const char *ssid, const char *password, uint32_t auth);
void cyw43_arch_disable_ap_mode(void);
#endif
