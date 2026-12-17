#include "pin_config.h"

#include <stdint.h>

#ifdef CLOCKWORK_HARDWARE_CONFIG_HEADER
#include CLOCKWORK_HARDWARE_CONFIG_HEADER
#else
#include "hardware_config.h"
#endif

static bool reserve_pin(bool used[30], unsigned pin)
{
    if (pin >= 29 || pin == 23 || pin == 24 || pin == 25 || used[pin]) return false;
    used[pin] = true;
    return true;
}

bool pin_config_valid(void)
{
    static const uint8_t sensors[3][4] = CLOCKWORK_SENSOR_PINS;
    static const uint8_t milliseconds[] = CLOCKWORK_MILLISECOND_SENSOR_PINS;
    bool used[30] = {false};
    if (!reserve_pin(used, CLOCKWORK_ENABLE_PIN) ||
        !reserve_pin(used, CLOCKWORK_STEP_PIN) ||
        !reserve_pin(used, CLOCKWORK_DIR_PIN)) return false;
    for (unsigned hand = 0; hand < 3; ++hand) {
        for (unsigned i = 0; i < 4; ++i) {
            if (!reserve_pin(used, sensors[hand][i])) return false;
        }
    }
    for (unsigned i = 0; i < 4; ++i) {
        if (!reserve_pin(used, milliseconds[i])) return false;
    }
    return reserve_pin(used, CLOCKWORK_LED_DATA_PIN);
}
