#ifndef BM_UART_H
#define BM_UART_H

#include <stdint.h>
#include <stdarg.h>
#include "bm.h"

/* UART0 Register Definitions */
#define UART0_FIFO   REG32(0x60000000)
#define UART0_STATUS REG32(0x6000001C)
#define UART0_CONF0  REG32(0x60000020)

/* 1. Transmit single character (blocking until TX FIFO has space) */
static inline void bm_putc(char c)
{
    while (((UART0_STATUS >> 16) & 0xFF) >= 126)
        ;
    UART0_FIFO = (uint8_t)c;
}

/* 2. Transmit null-terminated string (auto-converts \n to \r\n) */
static inline void bm_puts(const char *s)
{
    while (*s) {
        if (*s == '\n') {
            bm_putc('\r');
        }
        bm_putc(*s++);
    }
}

/* 3. Print signed 32-bit decimal integer */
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

/* 4. Print 32-bit value as 8-digit uppercase hexadecimal (0xXXXXXXXX) */
static inline void bm_print_hex(uint32_t val)
{
    const char hex[] = "0123456789ABCDEF";
    bm_putc('0');
    bm_putc('x');
    for (int i = 28; i >= 0; i -= 4) {
        bm_putc(hex[(val >> i) & 0xF]);
    }
}

/* 5. Return number of unread bytes waiting in RX FIFO */
static inline int bm_rx_count(void)
{
    return (int)(UART0_STATUS & 0xFF);
}

/* 6. Read single character from RX FIFO (blocking) */
static inline char bm_getc(void)
{
    while (bm_rx_count() == 0) {
        BM_YIELD();
    }
    return (char)(UART0_FIFO & 0xFF);
}

/* 7. Internal helper for padded number formatting */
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

/* 8. Lightweight formatted print (%d, %u, %x, %s, %c, %%) */
static inline void mini_printf(const char *fmt, ...)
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

#endif /* BM_UART_H */