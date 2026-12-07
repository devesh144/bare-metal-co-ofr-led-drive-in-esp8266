#ifndef BM_TIMER_H
#define BM_TIMER_H

#include "bm_uart.h"
#include "esp_attr.h"
#include "freertos/FreeRTOS.h"

#define FRC1_LOAD           REG32(0x60000600)
#define FRC1_COUNT          REG32(0x60000604)
#define FRC1_CTRL           REG32(0x60000608)
#define FRC1_INT            REG32(0x6000060C)
#define DPORT_EDGE_INT_ENA  REG32(0x3FF00004)

#define FRC1_DIV1           (0U << 2)
#define FRC1_DIV16          (1U << 2)
#define FRC1_DIV256         (2U << 2)
#define FRC1_RELOAD         (1U << 6)
#define FRC1_ENABLE         (1U << 7)

#define INUM_GPIO           4
#define INUM_FRC1           9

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