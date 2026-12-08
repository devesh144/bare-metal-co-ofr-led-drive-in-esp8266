#include "bm_timer.h"
#include "esp_log.h"

#define BTN             0                           /* Onboard FLASH button (GPIO0) */
#define LOCKOUT_CYCLES  (50U * CPU_MHZ * 1000U)     /* 50 ms debounce lockout at 80 MHz */

#define GPIO_INT_LOW    (4U << 7)                   /* Trigger when pin is LOW (0) */
#define GPIO_INT_HIGH   (5U << 7)                   /* Trigger when pin is HIGH (1) */

static volatile uint32_t presses = 0;
static volatile uint32_t last_cc = 0;
static volatile uint8_t  waiting_release = 0;

void IRAM_ATTR gpio_isr(void *arg)
{
    (void)arg;
    uint32_t status = GPIO_STATUS_REG;
    GPIO_STATUS_W1TC = status;

    if (status & (1U << BTN)) {
        uint32_t now = bm_ccount();

        if (!waiting_release) {
            /* Button pressed (GPIO0 is LOW) */
            if ((uint32_t)(now - last_cc) > LOCKOUT_CYCLES) {
                last_cc = now;
                presses++;
            }
            /* Switch to HIGH-level trigger so ISR waits for button release */
            waiting_release = 1;
            GPIO_PIN_REG(BTN) = (GPIO_PIN_REG(BTN) & ~(7U << 7)) | GPIO_INT_HIGH;
        } else {
            /* Button released (GPIO0 is HIGH again) */
            last_cc = now;
            waiting_release = 0;
            /* Re-arm LOW-level trigger for the next press */
            GPIO_PIN_REG(BTN) = (GPIO_PIN_REG(BTN) & ~(7U << 7)) | GPIO_INT_LOW;
        }
        GPIO_STATUS_W1TC = (1U << BTN);
    }
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    bm_output(BM_LED_PIN);
    bm_led(0);
    bm_input(BTN, true);

    /* Arm LOW-level interrupt on GPIO0 (bypasses slow RC capacitor edge) */
    GPIO_PIN_REG(BTN) = (GPIO_PIN_REG(BTN) & ~(7U << 7)) | GPIO_INT_LOW;
    GPIO_STATUS_W1TC = 0xFFFF;

    _xt_isr_mask(1U << INUM_GPIO);
    _xt_isr_attach(INUM_GPIO, gpio_isr, NULL);
    _xt_isr_unmask(1U << INUM_GPIO);

    mini_printf("Ready! Press FLASH button...\n");

    uint32_t last = 0;
    while (1) {
        if (presses != last) {
            last = presses;
            mini_printf("FLASH interrupt #%u\n", last);

            bm_led(1);
            bm_delay_ms(150);
            bm_led(0);
        }
        BM_YIELD();
    }
}