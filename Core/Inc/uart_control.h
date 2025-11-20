#ifndef __UART_CONTROL_H
#define __UART_CONTROL_H

#include <stdarg.h>

#include <stdint.h>
#include <stdbool.h>
#include "main.h"

extern volatile uint8_t cmd_ready;

void debug_print(const char *fmt, ...);
#endif