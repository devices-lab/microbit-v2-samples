#include "MicroBit.h"
#include "Tests.h"
#include "jacdac.h"
#include "jacdac/dist/c/temperature.h"

// Call after jacdac_init(), with jd_role_manager_init() in app_init_services() (see main.cpp).
void jacdac_temperature_test() {
    jd_role_t *thermometer = jd_role_alloc("thermometer", JD_SERVICE_CLASS_TEMPERATURE);
    while (1) {
        int32_t t; // i22.10 degrees C
        if (!jd_is_connected(thermometer))
            uBit.display.print('X');
        else if (jd_read_register(thermometer, JD_TEMPERATURE_REG_TEMPERATURE, &t, sizeof(t), 1000))
            uBit.display.scroll((int)(t >> 10));
        uBit.sleep(500);
    }
}
