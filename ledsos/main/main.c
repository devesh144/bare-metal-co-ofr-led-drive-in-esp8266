#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

#define GPIO_OUT_W1TS    (*(volatile uint32_t *)0x60000304)
#define GPIO_OUT_W1TC    (*(volatile uint32_t *)0x60000308)
#define GPIO_ENABLE_W1TS (*(volatile uint32_t *)0x60000310)
#define IOMUX_GPIO2      (*(volatile uint32_t *)0x60000838)

/* Durations in ms: even index = LED ON (active-low), odd index = LED OFF */
static const uint16_t seq[] = {
    200, 200, 200, 200, 200, 600,  /* S: dot dot dot */
    600, 200, 600, 200, 600, 600,  /* O: dash dash dash */
    200, 200, 200, 200, 200, 1400  /* S + word gap */
};

#define SEQ_LEN (sizeof(seq) / sizeof(seq[0]))

void app_main(void)
{
    /* Select Function 0 (GPIO2) in PERIPHS_IO_MUX_GPIO2_U (0x60000838) */
    IOMUX_GPIO2 &= ~((3U << 4) | (1U << 8));
    GPIO_ENABLE_W1TS = (1U << 2);

    uint32_t idx = 0;
    int64_t t0 = esp_timer_get_time();
    uint32_t other_work = 0;

    GPIO_OUT_W1TC = (1U << 2); /* First element: LED ON (active-low) */

    while (1) {
        int64_t duration_us = (int64_t)seq[idx] * 1000LL;

        if ((esp_timer_get_time() - t0) >= duration_us) {
            t0 += duration_us; /* Maintain phase without drift */
            idx = (idx + 1U) % SEQ_LEN;

            if (idx % 2U == 0U) {
                GPIO_OUT_W1TC = (1U << 2); /* ON */
            } else {
                GPIO_OUT_W1TS = (1U << 2); /* OFF */
            }
        }

        other_work++; /* Proof that loop never blocks */
        vTaskDelay(1);
    }
}
