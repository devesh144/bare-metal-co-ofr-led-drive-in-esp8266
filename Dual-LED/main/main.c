#include "bm.h"

#define EXT_LED 4

void app_main(void)
{
    bm_output(BM_LED_PIN);
    bm_output(EXT_LED);

    while (1) {
        bm_led(1);          /* onboard ON */
        bm_low(EXT_LED);    /* external OFF */
        bm_delay_ms(300);

        bm_led(0);          /* onboard OFF */
        bm_high(EXT_LED);   /* external ON */
        bm_delay_ms(300);

        BM_YIELD();
    }
}
