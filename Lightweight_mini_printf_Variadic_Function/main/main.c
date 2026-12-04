#include <stdarg.h>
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

static inline void bm_put_num(uint32_t v, unsigned base, int width, char pad, int neg)
{
    char buf[12];
    int n = 0;

    do {
        uint32_t d = v % base;
        buf[n++] = (char)(d < 10 ? '0' + d : 'a' + d - 10);
        v /= base;
    } while (v);

    int len = n + (neg ? 1 : 0);
    if (neg && pad == '0') {
        bm_putc('-');
    }
    for (; len < width; len++) {
        bm_putc(pad);
    }
    if (neg && pad != '0') {
        bm_putc('-');
    }
    while (n--) {
        bm_putc(buf[n]);
    }
}

static void mini_printf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);

    for (; *fmt; fmt++) {
        if (*fmt != '%') {
            if (*fmt == '\n') {
                bm_putc('\r');
            }
            bm_putc(*fmt);
            continue;
        }

        fmt++;
        char pad = ' ';
        int width = 0;

        if (*fmt == '0') {
            pad = '0';
            fmt++;
        }
        while (*fmt >= '0' && *fmt <= '9') {
            width = width * 10 + (*fmt - '0');
            fmt++;
        }

        switch (*fmt) {
            case 'd': {
                int32_t v = va_arg(ap, int32_t);
                if (v < 0) {
                    bm_put_num(0U - (uint32_t)v, 10, width, pad, 1);
                } else {
                    bm_put_num((uint32_t)v, 10, width, pad, 0);
                }
                break;
            }
            case 'u':
                bm_put_num(va_arg(ap, uint32_t), 10, width, pad, 0);
                break;
            case 'x':
                bm_put_num(va_arg(ap, uint32_t), 16, width, pad, 0);
                break;
            case 's': {
                const char *s = va_arg(ap, const char *);
                bm_puts(s ? s : "(null)");
                break;
            }
            case 'c':
                bm_putc((char)va_arg(ap, int));
                break;
            case '%':
                bm_putc('%');
                break;
            case '\0':
                va_end(ap);
                return;
            default:
                bm_putc('%');
                bm_putc(*fmt);
                break;
        }
    }

    va_end(ap);
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    uint32_t n = 0;
    while (1) {
        mini_printf("n=%d hex=0x%08x name=%s ch=%c neg=%5d|\n",
                    (int32_t)n,
                    (uint32_t)(n * 4096),
                    "esp",
                    'A' + (int)(n % 26),
                    -(int32_t)n);
        n++;
        bm_delay_ms(500);
        BM_YIELD();
    }
}