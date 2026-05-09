#ifndef PWM_DIMMER_H
#define PWM_DIMMER_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

typedef enum
{
  PWM_DIMMER_MODE_MANUAL_STEP = 0,
  PWM_DIMMER_MODE_AUTO_FADE
} PwmDimmer_ModeTypeDef;

typedef struct
{
  TIM_HandleTypeDef *pwm_timer;
  uint32_t pwm_channel;
  uint32_t period;
  uint32_t tick;
  uint8_t duty_percent;
  int8_t auto_direction;
  uint8_t auto_reached_max;
  uint8_t phase;
  PwmDimmer_ModeTypeDef mode;
} PwmDimmer_HandleTypeDef;

void PwmDimmer_Init(PwmDimmer_HandleTypeDef *dimmer,
                    TIM_HandleTypeDef *pwm_timer,
                    uint32_t pwm_channel,
                    uint32_t period);
void PwmDimmer_OnSecondTick(PwmDimmer_HandleTypeDef *dimmer);

#endif /* PWM_DIMMER_H */
