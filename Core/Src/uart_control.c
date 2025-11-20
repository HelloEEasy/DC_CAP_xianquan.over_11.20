#include "uart_control.h"
#include <stdarg.h>
#include <stdio.h>
#include "main.h" // main.h 通常包含 HAL 的头文件和项目的外部句柄声明
#include "stm32f1xx_hal_uart.h"
#include <stdint.h>

volatile uint8_t cmd_ready = 0;
extern UART_HandleTypeDef huart1; 

void debug_print(const char *fmt, ...)
{
    char buf[256];
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    if (len < 0) return;
    if (len > (int)sizeof(buf)) len = sizeof(buf);
    /* 使用阻塞传输保持实现简单且可靠用于调试 */
    HAL_UART_Transmit(&huart1, (uint8_t *)buf, (uint16_t)len, 200);
}
