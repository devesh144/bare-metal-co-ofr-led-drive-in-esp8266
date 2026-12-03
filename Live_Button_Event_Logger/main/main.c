#include "bm_uart.h"
#include "esp_log.h"
#include "esp_timer.h"

#define IOMUX_GPIO0    REG32(0x60000834)
#define GPIO_EN_CLR    REG32(0x60000314)
#define GPIO_IN_REG    REG32(0x60000318)

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    /* Configure GPIO0 pin mux to GPIO mode (func 0) with internal pull-up enabled */
    IOMUX_GPIO0 = (IOMUX_GPIO0 & ~0x130) | (1U << 7);
    GPIO_EN_CLR = (1U << 0); /* Set GPIO0 as input */

    int stable = 1, counter = 0;
    uint32_t presses = 0, releases = 0;

    bm_puts("Button logger ready\n");
    while (1) {
        int raw = (int)(GPIO_IN_REG & 1U);
        if (raw == stable) {
            counter = 0;
        } else if (++counter >= 20) {
            stable = raw;
            counter = 0;
            uint32_t ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
            bm_puts("[");
            bm_print_int((int32_t)ms);
            bm_puts(" ms] ");
            if (stable == 0) {
                presses++;
                bm_puts("PRESS #");
                bm_print_int((int32_t)presses);
            } else {
                releases++;
                bm_puts("RELEASE #");
                bm_print_int((int32_t)releases);
            }
            bm_puts("\n");
        }
        bm_delay_ms(1);
        BM_YIELD();
    }
}