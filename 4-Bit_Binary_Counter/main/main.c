#include "bm.h"

static const int pins[4] = {4, 5, 12, 13}; /* bit0 .. bit3 */

static void show(uint8_t value)
{
    for (int b = 0; b < 4; b++) {
        bm_write(pins[b], (value >> b) & 1U);
    }
}

void app_main(void)
{
    for (int b = 0; b < 4; b++) {
        bm_output(pins[b]);
    }

    uint8_t count = 0;
    while (1) {
        show(count);
        count = (count + 1) & 0x0F; /* wraps 15 -> 0 */
        bm_delay_ms(500);
        BM_YIELD();
    }
}