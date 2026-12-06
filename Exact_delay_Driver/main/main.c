#include "bm_timer.h"
#include "esp_log.h"

#define TICKS_PER_US    5U      /* 80 MHz / 16 = 5 MHz -> 5 ticks per us */

/* Busy-wait using FRC1 down-counter (us <= 1,000,000) */
static void hw_delay_us(uint32_t us)
{
    uint32_t start = frc1_now();
    uint32_t need  = us * TICKS_PER_US;

    while (((start - frc1_now()) & FRC1_MASK) < need) {
        /* wait */
    }
}

static void hw_delay_ms(uint32_t ms)
{
    while (ms--) {
        hw_delay_us(1000);
    }
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    /* Free-running 23-bit down-counter at 5 MHz */
    FRC1_CTRL = FRC1_ENABLE | FRC1_RELOAD | FRC1_DIV16;
    FRC1_LOAD = FRC1_MASK;

    bm_output(4);

    /* Benchmark software/RTOS 100 ms delay against hardware FRC1 ticks */
    for (int k = 0; k < 5; k++) {
        uint32_t t0 = frc1_now();
        bm_delay_ms(100);
        uint32_t ticks = (t0 - frc1_now()) & FRC1_MASK;

        mini_printf("bm_delay_ms(100) = %u FRC1 ticks (ideal 500000)\n", ticks);
    }

    /* Generate 1 kHz square wave (500 us HIGH, 500 us LOW) on GPIO4 */
    while (1) {
        bm_high(4);
        hw_delay_us(500);
        bm_low(4);
        hw_delay_us(500);
        BM_YIELD();
    }
}