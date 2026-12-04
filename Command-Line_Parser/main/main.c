#include <string.h>
#include "bm_uart.h"
#include "esp_log.h"

#define LINE_MAX 32

static int led_state = 0;

static void execute(const char *cmd)
{
    if (strcmp(cmd, "on") == 0) {
        led_state = 1;
        bm_led(1);
        bm_puts("OK on\n");
    } else if (strcmp(cmd, "off") == 0) {
        led_state = 0;
        bm_led(0);
        bm_puts("OK off\n");
    } else if (strcmp(cmd, "status") == 0) {
        bm_puts(led_state ? "LED is ON\n" : "LED is OFF\n");
    } else if (strcmp(cmd, "help") == 0) {
        bm_puts("commands: on off status help\n");
    } else if (cmd[0] != 0) {
        bm_puts("unknown command\n");
    }
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    bm_output(BM_LED_PIN);
    bm_led(0);

    char line[LINE_MAX];
    int len = 0;
    bm_puts("> ");

    while (1) {
        char c = bm_getc();
        if (c == '\r' || c == '\n') {
            bm_puts("\n");
            line[len] = '\0';
            execute(line);
            len = 0;
            bm_puts("> ");
        } else if ((c == 0x7F || c == '\b') && len > 0) {
            len--;
            bm_puts("\b \b");
        } else if (len < LINE_MAX - 1 && c >= 32 && c < 127) {
            line[len++] = c;
            bm_putc(c);
        }
    }
}