#ifndef BM_H
#define BM_H
#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define REG32(a)       (*(volatile uint32_t *)(a))
#define GPIO_OUT_REG     REG32(0x60000300)
#define GPIO_OUT_W1TS    REG32(0x60000304)
#define GPIO_OUT_W1TC    REG32(0x60000308)
#define GPIO_EN_REG      REG32(0x6000030C)
#define GPIO_EN_W1TS     REG32(0x60000310)
#define GPIO_EN_W1TC     REG32(0x60000314)
#define GPIO_IN_REG      REG32(0x60000318)
#define GPIO_STATUS_REG  REG32(0x6000031C)
#define GPIO_STATUS_W1TC REG32(0x60000324)
#define GPIO_PIN_REG(n)  REG32(0x60000328 + 4U * (n))

#define CPU_MHZ          80U
#define BM_LED_PIN       2

static const uint8_t bm_iomux_off[16] = {
    0x34,0x18,0x38,0x14,0x3C,0x40,0x1C,0x20,
    0x24,0x28,0x2C,0x30,0x04,0x08,0x0C,0x10};
static const uint8_t bm_gpio_func[16] = {
    0,3,0,3,0,0,3,3,3,3,3,3,3,3,3,3};

static inline void bm_pin_mux(int n)
{
    uint32_t f = bm_gpio_func[n];
    uint32_t v = REG32(0x60000800 + bm_iomux_off[n]);
    v &= ~((3U << 4) | (1U << 8));
    v |= ((f & 3U) << 4) | ((f >> 2) << 8);
    REG32(0x60000800 + bm_iomux_off[n]) = v;
}

static inline void bm_pullup(int n, bool on)
{
    uint32_t a = 0x60000800 + bm_iomux_off[n];
    if (on) REG32(a) |= (1U << 7);
    else REG32(a) &= ~(1U << 7);
}

static inline void bm_output(int n) { bm_pin_mux(n); GPIO_EN_W1TS = 1U << n; }
static inline void bm_input(int n, bool pullup)
{
    bm_pin_mux(n); GPIO_EN_W1TC = 1U << n; bm_pullup(n, pullup);
}
static inline void bm_high(int n) { GPIO_OUT_W1TS = 1U << n; }
static inline void bm_low(int n) { GPIO_OUT_W1TC = 1U << n; }
static inline void bm_write(int n, int v) { if (v) bm_high(n); else bm_low(n); }
static inline int bm_read(int n) { return (GPIO_IN_REG >> n) & 1U; }
static inline void bm_toggle(int n) { GPIO_OUT_REG ^= 1U << n; }
static inline void bm_led(int on) { bm_write(BM_LED_PIN, !on); } /* active low */

static inline uint32_t bm_ccount(void)
{
    uint32_t c;
    __asm__ __volatile__("rsr %0, ccount" : "=a"(c));
    return c;
}
static inline void bm_delay_us(uint32_t us)
{
    uint32_t t0 = bm_ccount(), need = us * CPU_MHZ;
    while ((uint32_t)(bm_ccount() - t0) < need);
}
static inline void bm_delay_ms(uint32_t ms)
{
    while (ms--) bm_delay_us(1000);
}
/* milliseconds since first call; call at least once per 50 s */
static inline uint32_t bm_millis(void)
{
    static uint32_t last; static uint64_t acc; static bool init;
    uint32_t c = bm_ccount();
    if (!init) { init = true; last = c; }
    acc += (uint32_t)(c - last);
    last = c;
    return (uint32_t)(acc / (CPU_MHZ * 1000ULL));
}
#define BM_YIELD() vTaskDelay(1)
#endif
