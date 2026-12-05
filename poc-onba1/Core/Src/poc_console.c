#include "poc_console.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define POC_CONSOLE_TIMEOUT_MS 100U

static UART_HandleTypeDef *console_uart;

void poc_console_init(UART_HandleTypeDef *huart)
{
    console_uart = huart;
}

void poc_console_write(const char *message)
{
    if (console_uart == NULL || message == NULL) return;
    size_t length = strlen(message);
    if (length > UINT16_MAX) length = UINT16_MAX;
    (void)HAL_UART_Transmit(console_uart, (const uint8_t *)message, (uint16_t)length,
                            POC_CONSOLE_TIMEOUT_MS);
}

void poc_console_printf(const char *format, ...)
{
    char buffer[160];
    va_list args;
    va_start(args, format);
    (void)vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    poc_console_write(buffer);
}
