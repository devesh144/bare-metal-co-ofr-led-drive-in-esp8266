#include "bm_uart.h"
#include "esp_log.h"

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    bm_output(BM_LED_PIN);
    bm_led(0);

    bm_puts("\n--- Bare-Metal UART Ready ---\n");
    bm_puts("GPIO_ENABLE = ");
    bm_print_hex(GPIO_EN_REG);
    bm_puts("\nPress '1' (ON) or '0' (OFF):\n");

    while (1) {
        if (bm_rx_count() > 0) {
            char rx = (char)(UART0_FIFO & 0xFF);
            if (rx == '1') {
                bm_led(1);
                bm_puts("CMD -> LED ON\n");
            } else if (rx == '0') {
                bm_led(0);
                bm_puts("CMD -> LED OFF\n");
            }
        }
        BM_YIELD();
    }
}