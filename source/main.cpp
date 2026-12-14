#include "MicroBit.h"
#include "jacdac.h"
#include "jacdac/dist/c/button.h"

MicroBit uBit;
static jd_role_t *button;
static volatile int presses;

static void on_event(void *, int event, void *service, void *pkt) {
    if (event == JD_CLIENT_EV_SERVICE_PACKET && jacdac_role_bound(button) &&
        service == button->service && jd_event_code((jd_packet_t *)pkt) == JD_BUTTON_EV_DOWN)
        presses++;
}

extern "C" void app_init_services(void) {
    jd_role_manager_init();
    button = jd_role_alloc("button", JD_SERVICE_CLASS_BUTTON);
    jd_client_subscribe(on_event, NULL);
}

int main() {
    uBit.init();
    jacdac_init(uBit.io.P12);

    int shown = -1;
    while (1) {
        if (!jacdac_role_bound(button)) {
            uBit.display.print('X');
            shown = -1;
        } else if (presses != shown) {
            shown = presses;
            if (shown < 10)
                uBit.display.print(ManagedString(shown));
            else
                uBit.display.scroll(ManagedString(shown));
        }
        uBit.sleep(100);
    }
}
