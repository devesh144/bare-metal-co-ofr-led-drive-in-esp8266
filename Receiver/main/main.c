#include "bm_uart.h"
#include "esp_log.h"

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    bm_puts("Type something:\n");
    while (1) {
        char c = bm_getc();
        if (c == '\r' || c == '\n') {
            bm_puts("\n");   /* Sends both \r and \n cleanly */
        } else {
            bm_putc(c);
        }
    }
}