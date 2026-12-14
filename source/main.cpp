#include "MicroBit.h"
#include "Tests.h"

#include "jacdac.h"
#include "jacdac/dist/c/button.h"


MicroBit uBit;
static jd_role_t *button;
static int presses;

static void on_connected(MicroBitEvent) {
    uBit.display.print(presses);
}

static void on_disconnected(MicroBitEvent) {
    uBit.display.print('X');
}

static void on_press(MicroBitEvent) {
    uBit.display.print(++presses);
}

extern "C" void app_init_services(void) {
    jd_role_manager_init();
    button = jd_role_alloc("button", JD_SERVICE_CLASS_BUTTON);
}

int main() {
    uBit.init();
    jacdac_init(uBit.io.P12);
    jd_listen(button, JD_ROLE_EV_CONNECTED, on_connected);
    jd_listen(button, JD_ROLE_EV_DISCONNECTED, on_disconnected);
    jd_listen(button, JD_BUTTON_EV_DOWN, on_press);
    // uBit.display.print('X');
    // jacdac_temperature_test();
    release_fiber();
}
