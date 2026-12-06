#ifndef BM_TIMER_H
#define BM_TIMER_H

#include <stdint.h>
#include "esp_attr.h"
#include "esp8266/rom_functions.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#if __has_include("bm.h")
#include "bm.h"
#endif

#if __has_include("bm_uart.h")
#include "bm_uart.h"
#endif

/* Basic Register Access & UART/RTOS Fallbacks */
#ifndef REG32
#define REG32(addr)         (*(volatile uint32_t *)(addr))
#endif

#ifndef mini_printf
#define mini_printf         ets_printf
#endif

#ifndef bm_delay_ms
#define bm_delay_ms(ms)     vTaskDelay((ms) / portTICK_PERIOD_MS)
#endif

#ifndef BM_YIELD
#define BM_YIELD()          taskYIELD()
#endif

/* Direct GPIO Register Fallbacks (if bm.h is not present) */
#ifndef GPIO_OUT_W1TS
#define GPIO_OUT_W1TS       REG32(0x60000304)
#endif

#ifndef GPIO_OUT_W1TC
#define GPIO_OUT_W1TC       REG32(0x60000308)
#endif

#ifndef GPIO_ENABLE_W1TS
#define GPIO_ENABLE_W1TS    REG32(0x60000310)
#endif

#ifndef bm_output
#define bm_output(pin)      do { \
    if ((pin) == 4) { \
        REG32(0x6000083C) &= ~(0x13U << 4); /* Set IO_MUX_GPIO4_U to GPIO function (0) */ \
    } \
    GPIO_ENABLE_W1TS = (1U << (pin)); \
} while (0)
#endif

#ifndef bm_high
#define bm_high(pin)        (GPIO_OUT_W1TS = (1U << (pin)))
#endif

#ifndef bm_low
#define bm_low(pin)         (GPIO_OUT_W1TC = (1U << (pin)))
#endif

/* FRC1 & DPORT Hardware Registers */
#define FRC1_LOAD           REG32(0x60000600)
#define FRC1_COUNT          REG32(0x60000604)
#define FRC1_CTRL           REG32(0x60000608)
#define FRC1_INT            REG32(0x6000060C)
#define DPORT_EDGE_INT_ENA  REG32(0x3FF00004)

/* FRC1_CTRL Bit Definitions */
#define FRC1_DIV1           (0U << 2)
#define FRC1_DIV16          (1U << 2)
#define FRC1_DIV256         (2U << 2)
#define FRC1_RELOAD         (1U << 6)
#define FRC1_ENABLE         (1U << 7)
#define FRC1_MASK           0x7FFFFFU

/* Xtensa CPU Interrupt Numbers */
#define INUM_GPIO           4
#define INUM_FRC1           9

/* Read current 23-bit down-counter value */
static inline uint32_t frc1_now(void)
{
    return FRC1_COUNT & FRC1_MASK;
}

/* Calculate elapsed ticks since 'start' (handles 23-bit wrap-around) */
static inline uint32_t frc1_elapsed(uint32_t start)
{
    return (start - frc1_now()) & FRC1_MASK;
}

/* Start FRC1 as a periodic interrupt source */
static inline void frc1_start_irq(void (*isr)(void *), uint32_t div, uint32_t load)
{
    _xt_isr_mask(1U << INUM_FRC1);
    _xt_isr_attach(INUM_FRC1, isr, NULL);
    DPORT_EDGE_INT_ENA |= (1U << 1);
    FRC1_CTRL = FRC1_ENABLE | FRC1_RELOAD | div;
    FRC1_LOAD = load;
    _xt_isr_unmask(1U << INUM_FRC1);
}

#endif /* BM_TIMER_H */