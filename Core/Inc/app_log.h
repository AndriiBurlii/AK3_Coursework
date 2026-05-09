#ifndef APP_LOG_H
#define APP_LOG_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

void AppLog_Init(UART_HandleTypeDef *huart);
void AppLog_PrintTick(uint32_t tick,
                      const char *mode,
                      const char *event,
                      uint8_t duty_percent,
                      uint32_t compare);

#endif /* APP_LOG_H */
