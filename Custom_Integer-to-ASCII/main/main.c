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

static inline void bm_print_int(int32_t v)
{
    char buf[11];
    int n = 0;
    uint32_t u;

    if (v < 0) {
        bm_putc('-');
        u = 0U - (uint32_t)v;
    } else {
        u = (uint32_t)v;
    }

    do {
        buf[n++] = (char)('0' + (u % 10));
        u /= 10;
    } while (u);

    while (n--) {
        bm_putc(buf[n]);
    }
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    int32_t tests[] = {0, 7, 42, -1, 123456, -2147483647 - 1, 2147483647};
    for (int i = 0; i < 7; i++) {
        bm_print_int(tests[i]);
        bm_puts("\n");
    }

    while (1) {
        BM_YIELD();
    }
}