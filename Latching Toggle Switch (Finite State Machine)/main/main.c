#include <stdio.h>
#include "bm.h"

#define RTC_GPIO_OUT     REG32(0x60000768)
#define RTC_GPIO_ENABLE  REG32(0x60000774)
#define RTC_GPIO_PIN_MUX REG32(0x600007A0)

static inline void gpio16_init(void) {
    RTC_GPIO_PIN_MUX = (RTC_GPIO_PIN_MUX & ~0x3U) | 1U;
    RTC_GPIO_ENABLE |= 1U;
}
static inline void gpio16_led(int on) {
    if (on) RTC_GPIO_OUT &= ~1U; /* active low */
    else    RTC_GPIO_OUT |= 1U;
}

typedef enum { ST_IDLE, ST_PRESS_DEBOUNCE, ST_HELD, ST_REL_DEBOUNCE } btn_state_t;

#define BTN_PIN     0
#define DEBOUNCE_MS 20

void app_main(void)
{
    bm_output(BM_LED_PIN);
    gpio16_init();
    bm_input(BTN_PIN, true);

    bm_led(0);
    gpio16_led(0);
    printf("\n[READY] Press FLASH (GPIO 0) to toggle LED...\n");

    btn_state_t st = ST_IDLE;
    uint32_t t_start = 0;
    int led = 0;

    while (1) {
        int pressed = (bm_read(BTN_PIN) == 0);
        uint32_t now = bm_millis();

        switch (st) {
            case ST_IDLE:
                if (pressed) { t_start = now; st = ST_PRESS_DEBOUNCE; }
                break;
            case ST_PRESS_DEBOUNCE:
                if (!pressed) st = ST_IDLE;
                else if (now - t_start >= DEBOUNCE_MS) {
                    led = !led;
                    bm_led(led);
                    gpio16_led(led);
                    printf("[TOGGLE] LED = %d\n", led);
                    st = ST_HELD;
                }
                break;
            case ST_HELD:
                if (!pressed) { t_start = now; st = ST_REL_DEBOUNCE; }
                break;
            case ST_REL_DEBOUNCE:
                if (pressed) st = ST_HELD;
                else if (now - t_start >= DEBOUNCE_MS) st = ST_IDLE;
                break;
        }
        BM_YIELD();
    }
}