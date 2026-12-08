#include "bm_timer.h"
#include "esp_log.h"

static volatile uint32_t sys_ms = 0;

void IRAM_ATTR on_1ms(void *arg)
{
    (void)arg;
    FRC1_INT = 1;
    sys_ms++;
}

typedef struct {
    uint32_t period_ms;
    uint32_t last_ms;
} soft_timer_t;

static int timer_expired(soft_timer_t *t)
{
    uint32_t now = sys_ms;
    if ((uint32_t)(now - t->last_ms) >= t->period_ms) {
        t->last_ms += t->period_ms;
        return 1;
    }
    return 0;
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    bm_output(BM_LED_PIN);
    bm_output(4);

    /* 80 MHz / 16 = 5 MHz; 5000 ticks = 1.000 ms */
    frc1_start_irq(on_1ms, FRC1_DIV16, 5000);

    soft_timer_t t1hz = {1000, 0};
    soft_timer_t t5hz = {200, 0};
    int s1 = 0, s5 = 0;

    while (1) {
        if (timer_expired(&t1hz)) {
            s1 = !s1;
            bm_led(s1);
            mini_printf("1 Hz tick at %u ms\n", sys_ms);
        }
        if (timer_expired(&t5hz)) {
            s5 = !s5;
            bm_write(4, s5);
        }
        BM_YIELD();
    }
}