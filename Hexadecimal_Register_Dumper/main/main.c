#include "bm_uart.h"
#include "esp_log.h"

static void dump(const char *name, uint32_t addr)
{
    bm_puts(name);
    bm_puts(" @ ");
    bm_print_hex(addr);
    bm_puts(" = ");
    bm_print_hex(*(volatile uint32_t *)addr);
    bm_puts("\n");
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    bm_input(0, true);
    while (1) {
        dump("GPIO_OUT   ", 0x60000300);
        dump("GPIO_ENABLE", 0x6000030C);
        dump("GPIO_IN    ", 0x60000318);
        dump("UART_STATUS", 0x6000001C);
        bm_puts("\n");
        bm_delay_ms(1000);
        BM_YIELD();
    }
}