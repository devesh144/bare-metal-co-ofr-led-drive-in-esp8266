#include "bm_uart.h"
#include "esp_log.h"

void app_main(void)
{
    /* Disable ESP-IDF system logs so they don't collide with raw UART0 output */
    esp_log_level_set("*", ESP_LOG_NONE);

    const char msg[] = "HELLO\r\n";

    while (1) {
        for (int i = 0; msg[i]; i++) {
            bm_putc(msg[i]);
        }
        bm_delay_ms(1000);
        BM_YIELD();
    }
}