#include <stdint.h>
#include <stddef.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

typedef struct {
    volatile uint32_t OUT;          /* 0x00 */
    volatile uint32_t OUT_W1TS;     /* 0x04 */
    volatile uint32_t OUT_W1TC;     /* 0x08 */
    volatile uint32_t ENABLE;       /* 0x0C */
    volatile uint32_t ENABLE_W1TS;  /* 0x10 */
    volatile uint32_t ENABLE_W1TC;  /* 0x14 */
    volatile uint32_t IN;           /* 0x18 */
    volatile uint32_t STATUS;       /* 0x1C */
    volatile uint32_t STATUS_W1TS;  /* 0x20 */
    volatile uint32_t STATUS_W1TC;  /* 0x24 */
    volatile uint32_t PIN[16];      /* 0x28 ... 0x67 */
    volatile uint32_t SIGMA_DELTA;  /* 0x68 */
} GPIO_TypeDef;

_Static_assert(offsetof(GPIO_TypeDef, IN) == 0x18, "IN offset wrong");
_Static_assert(offsetof(GPIO_TypeDef, SIGMA_DELTA) == 0x68, "SD offset wrong");

#define GPIO        ((GPIO_TypeDef *)0x60000300)
#define IOMUX_GPIO2 (*(volatile uint32_t *)0x60000838)

/* ESP8266 IOMUX bit definitions */
#define IOMUX_FUNC_MASK  ((3U << 4) | (1U << 8))
#define IOMUX_FUNC_GPIO2 (0U)  /* Function 0 is GPIO2 on PERIPHS_IO_MUX_GPIO2_U */

void app_main(void)
{
    /* 1. Configure GPIO2 pin mux to GPIO function (Function 0) */
    IOMUX_GPIO2 = (IOMUX_GPIO2 & ~IOMUX_FUNC_MASK) | IOMUX_FUNC_GPIO2;

    /* 2. Ensure GPIO2 pin register is in normal push-pull output mode */
    GPIO->PIN[2] = 0;

    /* 3. Enable GPIO2 output driver */
    GPIO->ENABLE_W1TS = (1U << 2);

    while (1) {
        /* Set GPIO2 LOW */
        GPIO->OUT_W1TC = (1U << 2);
        vTaskDelay(pdMS_TO_TICKS(500));

        /* Set GPIO2 HIGH */
        GPIO->OUT_W1TS = (1U << 2);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
