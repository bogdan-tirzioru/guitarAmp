#ifndef POC_CONSOLE_H
#define POC_CONSOLE_H

#include "main.h"

/* Minimal blocking console on USART1 (BA1 SV1). The .ioc has no UART TX DMA,
 * so this replaces guitarAmp's DMA console. Main context only, never in an ISR. */
void poc_console_init(UART_HandleTypeDef *huart);
void poc_console_write(const char *message);
#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
void poc_console_printf(const char *format, ...);

#endif
