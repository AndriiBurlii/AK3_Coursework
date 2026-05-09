#include "app_log.h"

#include <stdio.h>

static UART_HandleTypeDef *appLogUart;

void AppLog_Init(UART_HandleTypeDef *huart)
{
  appLogUart = huart;
}

void AppLog_PrintTick(uint32_t tick,
                      const char *mode,
                      const char *event,
                      uint8_t duty_percent,
                      uint32_t compare)
{
  char message[128];
  int length;

  if (appLogUart == NULL)
  {
    return;
  }

  length = snprintf(message,
                    sizeof(message),
                    "tick=%lu mode=%s event=%s duty=%u%% compare=%lu\r\n",
                    (unsigned long)tick,
                    mode,
                    event,
                    (unsigned int)duty_percent,
                    (unsigned long)compare);

  if (length <= 0)
  {
    return;
  }

  if ((size_t)length >= sizeof(message))
  {
    length = (int)sizeof(message) - 1;
  }

  (void)HAL_UART_Transmit(appLogUart,
                          (uint8_t *)message,
                          (uint16_t)length,
                          20U);
}
