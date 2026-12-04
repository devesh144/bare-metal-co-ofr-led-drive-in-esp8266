#include "bm_uart.h"
#include "esp_log.h"

#define UART0_INT_RAW  REG32(0x60000004)
#define UART0_INT_ENA  REG32(0x6000000C)
#define UART0_INT_CLR  REG32(0x60000010)
#define UART0_CONF0    REG32(0x60000020)
#define LOOPBACK_BIT   (1U << 14)
#define TEST_LEN       256

static inline int bm_rx_count(void)
{
    return (int)(UART0_STATUS & 0xFF);
}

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
    bm_delay_ms(500);

    uint32_t errors = 0, received = 0;
    uint8_t expect = 0;

    /* Save and disable UART0 interrupts so SDK ISR doesn't steal RX FIFO bytes */
    uint32_t saved_int_ena = UART0_INT_ENA;
    UART0_INT_ENA = 0;
    UART0_INT_CLR = 0xFFFFFFFF;

    /* Wait for any pending TX bytes to finish before enabling loopback */
    while (((UART0_STATUS >> 16) & 0xFF) != 0)
        ;

    UART0_CONF0 |= LOOPBACK_BIT;              /* TX feeds RX internally */
    while (bm_rx_count()) {
        (void)UART0_FIFO;                     /* flush old input */
    }

    for (int chunk = 0; chunk < TEST_LEN / 64; chunk++) {
        for (int i = 0; i < 64; i++) {
            bm_putc((char)(chunk * 64 + i));  /* send 64 bytes */
        }
        /* Wait until TX FIFO is completely empty + small margin for last byte */
        while (((UART0_STATUS >> 16) & 0xFF) != 0)
            ;
        bm_delay_ms(5);

        while (bm_rx_count()) {
            uint8_t got = (uint8_t)(UART0_FIFO & 0xFF);
            if (got != expect) {
                errors++;
            }
            expect++;
            received++;
        }
    }

    UART0_CONF0 &= ~LOOPBACK_BIT;
    while (bm_rx_count()) {
        (void)UART0_FIFO;
    }
    UART0_INT_CLR = 0xFFFFFFFF;
    UART0_INT_ENA = saved_int_ena;            /* Restore UART0 interrupts */

    bm_puts("\n\nLoopback test: sent ");
    bm_print_int(TEST_LEN);
    bm_puts(", received ");
    bm_print_int((int32_t)received);
    bm_puts(", errors ");
    bm_print_int((int32_t)errors);
    bm_puts(errors == 0 && received == TEST_LEN ? " -> PASS\n" : " -> FAIL\n");

    while (1) {
        BM_YIELD();
    }
}