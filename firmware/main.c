#include <stdio.h>

#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"
#include "hardware/watchdog.h"

#include "config.h"
#include "millisecond_monitor.h"
#include "motion.h"
#include "portal.h"
#include "time_sync.h"

typedef enum {
    CONNECTING,
    ONLINE,
    SETUP
} state_t;

static bool start_setup(state_t *state)
{
    cyw43_arch_disable_sta_mode();
    if (!portal_start()) return false;
    *state = SETUP;
    return true;
}

int main(void)
{
    stdio_init_all();
    sleep_ms(2000);
    if (cyw43_arch_init() != 0) {
        printf("Wireless hardware initialization failed.\n");
        while (true) sleep_ms(1000);
    }
    motion_init();
    (void)millisecond_monitor_init();

    clock_config_t config;
    state_t state = SETUP;
    absolute_time_t connect_deadline = get_absolute_time();
    if (config_load(&config)) {
        cyw43_arch_enable_sta_mode();
        uint32_t auth = config.password[0] ? CYW43_AUTH_WPA2_AES_PSK : CYW43_AUTH_OPEN;
        if (cyw43_arch_wifi_connect_async(config.ssid, config.password, auth) == 0) {
            state = CONNECTING;
            connect_deadline = make_timeout_time_ms(20000);
            printf("Connecting to configured Wi-Fi.\n");
        } else if (!start_setup(&state)) {
            while (true) sleep_ms(1000);
        }
    } else if (!start_setup(&state)) {
        while (true) sleep_ms(1000);
    }

    while (true) {
        cyw43_arch_poll();
        time_sync_poll();
        millisecond_monitor_poll();
        int64_t unix_us;
        if (time_sync_unix_us(&unix_us)) {
            motion_update(unix_us, config.utc_offset_minutes);
        }
        if (state == CONNECTING) {
            int status = cyw43_tcpip_link_status(&cyw43_state, CYW43_ITF_STA);
            if (status == CYW43_LINK_UP) {
                printf("Wi-Fi connected; starting NTP.\n");
                time_sync_start(&config);
                state = ONLINE;
            } else if (status < 0 || time_reached(connect_deadline)) {
                printf("Wi-Fi unavailable; starting setup AP.\n");
                if (!start_setup(&state)) {
                    while (true) sleep_ms(1000);
                }
            }
        } else if (state == ONLINE) {
            int status = cyw43_tcpip_link_status(&cyw43_state, CYW43_ITF_STA);
            if (status != CYW43_LINK_UP) {
                printf("Wi-Fi disconnected; starting setup AP.\n");
                time_sync_stop();
                if (!start_setup(&state)) {
                    while (true) sleep_ms(1000);
                }
            }
        } else {
            clock_config_t updated;
            if (portal_take_config(&updated)) {
                printf("Configuration saved; restarting.\n");
                absolute_time_t deadline = make_timeout_time_ms(2000);
                while (!time_reached(deadline)) {
                    cyw43_arch_poll();
                    sleep_ms(5);
                }
                watchdog_reboot(0, 0, 0);
                while (true) tight_loop_contents();
            }
        }
        sleep_ms(5);
    }
}
