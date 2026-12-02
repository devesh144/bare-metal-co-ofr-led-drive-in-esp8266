#include "bm_uart.h"
#include "esp_log.h"

static inline void bm_puts(const char *s)
{
    while (*s) {
        if (*s == '\n') {
            bm_putc('\r');
        }
        bm_putc(*s++);
    }
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    uint32_t n = 0;
    while (1) {
        bm_puts("ESP8266 bare-metal says hello\n");
        n++;
        bm_delay_ms(1000);
        BM_YIELD();
    }
}