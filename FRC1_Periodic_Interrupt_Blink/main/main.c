#include "bm_timer.h"
#include "esp_log.h"

#define EXT_LED_PIN 4

static volatile uint32_t isr_count = 0;

void IRAM_ATTR on_timer(void *arg)
{
    (void)arg;
    FRC1_INT = 1;                                               /* clear the interrupt flag */
    GPIO_OUT_REG ^= (1U << BM_LED_PIN) | (1U << EXT_LED_PIN);   /* toggle onboard + external LED */
    isr_count++;
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    bm_output(BM_LED_PIN);
    bm_output(EXT_LED_PIN);

    /* 80 MHz / 256 = 312500 Hz; 156250 ticks = 0.5 s */
    frc1_start_irq(on_timer, FRC1_DIV256, 156250);

    uint32_t last = 0;
    while (1) {
        if (isr_count != last) {
            last = isr_count;
            mini_printf("interrupt #%u\n", last);
        }
        BM_YIELD();
    }
}