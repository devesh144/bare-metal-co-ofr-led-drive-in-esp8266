#ifndef BM_UART_H
#define BM_UART_H

#include <stdint.h>
#include "bm.h"

#define UART0_FIFO   REG32(0x60000000)
#define UART0_STATUS REG32(0x6000001C)

static inline void bm_putc(char c)
{
    /* Wait while TX FIFO has 126 or more bytes queued (128-byte max) */
    while (((UART0_STATUS >> 16) & 0xFF) >= 126)
        ;
    UART0_FIFO = (uint8_t)c;
}

#endif /* BM_UART_H */