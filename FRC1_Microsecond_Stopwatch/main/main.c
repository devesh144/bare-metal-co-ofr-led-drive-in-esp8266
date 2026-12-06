#include "bm_timer.h"
#include "esp_log.h"
#include "esp8266/rom_functions.h"
#define mini_printf ets_printf

#define FRC1_MASK       0x7FFFFFU
#define TICKS_PER_US    5U          /* 80 MHz / 16 = 5 MHz -> 5 ticks per us */

static inline uint32_t frc1_now(void)
{
    return FRC1_COUNT & FRC1_MASK;
}

static inline uint32_t frc1_elapsed(uint32_t start)
{
    /* Down-counter: masking with 0x7FFFFF handles 23-bit wrap-around cleanly */
    return (start - frc1_now()) & FRC1_MASK;
}

static uint32_t work(void)
{
    uint32_t s = 0;
    for (volatile uint32_t i = 0; i < 1000; i++) {
        s += i;
    }
    return s;
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    /* Free-running 23-bit down-counter at 5 MHz (0.2 us resolution, ~1.68 s span) */
    FRC1_CTRL = FRC1_ENABLE | FRC1_RELOAD | FRC1_DIV16;
    FRC1_LOAD = FRC1_MASK;

    while (1) {
        uint32_t t0 = frc1_now();
        (void)work();
        uint32_t ticks = frc1_elapsed(t0);

        mini_printf("work() took %u ticks = %u us\n", ticks, ticks / TICKS_PER_US);

        bm_delay_ms(1000);
        BM_YIELD();
    }
}