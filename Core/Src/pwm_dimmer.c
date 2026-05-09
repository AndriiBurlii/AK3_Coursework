#include "pwm_dimmer.h"

#include "app_log.h"

#define PWM_DIMMER_STEP_PERCENT 10U
#define PWM_DIMMER_MANUAL_UP_TICKS 4U

typedef enum
{
  PWM_DIMMER_PHASE_MANUAL_UP = 0,
  PWM_DIMMER_PHASE_AUTO_FADE,
  PWM_DIMMER_PHASE_SWITCH_MANUAL,
  PWM_DIMMER_PHASE_MANUAL_DOWN
} PwmDimmer_PhaseTypeDef;

static uint32_t PwmDimmer_ApplyDuty(PwmDimmer_HandleTypeDef *dimmer);
static void PwmDimmer_UpdateDebugLeds(uint8_t duty_percent);
static const char *PwmDimmer_ModeText(PwmDimmer_ModeTypeDef mode);

void PwmDimmer_Init(PwmDimmer_HandleTypeDef *dimmer,
                    TIM_HandleTypeDef *pwm_timer,
                    uint32_t pwm_channel,
                    uint32_t period)
{
  if (dimmer == NULL)
  {
    return;
  }

  dimmer->pwm_timer = pwm_timer;
  dimmer->pwm_channel = pwm_channel;
  dimmer->period = period;
  dimmer->tick = 0U;
  dimmer->duty_percent = 0U;
  dimmer->auto_direction = 1;
  dimmer->auto_reached_max = 0U;
  dimmer->phase = PWM_DIMMER_PHASE_MANUAL_UP;
  dimmer->mode = PWM_DIMMER_MODE_MANUAL_STEP;

  (void)PwmDimmer_ApplyDuty(dimmer);
}

void PwmDimmer_OnSecondTick(PwmDimmer_HandleTypeDef *dimmer)
{
  const char *event = "NONE";
  uint32_t compare;

  if ((dimmer == NULL) || (dimmer->pwm_timer == NULL))
  {
    return;
  }

  dimmer->tick++;

  if (dimmer->phase == PWM_DIMMER_PHASE_MANUAL_UP)
  {
    dimmer->mode = PWM_DIMMER_MODE_MANUAL_STEP;
    event = "SIM_MANUAL_STEP_UP";

    if (dimmer->duty_percent <= (100U - PWM_DIMMER_STEP_PERCENT))
    {
      dimmer->duty_percent += PWM_DIMMER_STEP_PERCENT;
    }

    if (dimmer->tick >= PWM_DIMMER_MANUAL_UP_TICKS)
    {
      dimmer->phase = PWM_DIMMER_PHASE_AUTO_FADE;
      dimmer->mode = PWM_DIMMER_MODE_AUTO_FADE;
      dimmer->auto_direction = 1;
      dimmer->auto_reached_max = 0U;
      event = "SIM_SWITCH_AUTO_FADE";
    }
  }
  else if (dimmer->phase == PWM_DIMMER_PHASE_AUTO_FADE)
  {
    dimmer->mode = PWM_DIMMER_MODE_AUTO_FADE;

    if (dimmer->auto_direction > 0)
    {
      event = "SIM_AUTO_FADE_UP";

      if (dimmer->duty_percent < 100U)
      {
        dimmer->duty_percent += PWM_DIMMER_STEP_PERCENT;
      }

      if (dimmer->duty_percent >= 100U)
      {
        dimmer->duty_percent = 100U;
        dimmer->auto_direction = -1;
        dimmer->auto_reached_max = 1U;
      }
    }
    else
    {
      event = "SIM_AUTO_FADE_DOWN";

      if (dimmer->duty_percent >= PWM_DIMMER_STEP_PERCENT)
      {
        dimmer->duty_percent -= PWM_DIMMER_STEP_PERCENT;
      }
      else
      {
        dimmer->duty_percent = 0U;
      }

      if ((dimmer->duty_percent == 0U) && (dimmer->auto_reached_max != 0U))
      {
        dimmer->phase = PWM_DIMMER_PHASE_SWITCH_MANUAL;
      }
    }
  }
  else if (dimmer->phase == PWM_DIMMER_PHASE_SWITCH_MANUAL)
  {
    dimmer->phase = PWM_DIMMER_PHASE_MANUAL_DOWN;
    dimmer->mode = PWM_DIMMER_MODE_MANUAL_STEP;
    dimmer->duty_percent = 100U;
    event = "SIM_SWITCH_MANUAL_STEP";
  }
  else
  {
    dimmer->mode = PWM_DIMMER_MODE_MANUAL_STEP;
    event = "SIM_MANUAL_STEP_DOWN";

    if (dimmer->duty_percent >= PWM_DIMMER_STEP_PERCENT)
    {
      dimmer->duty_percent -= PWM_DIMMER_STEP_PERCENT;
    }
    else
    {
      dimmer->duty_percent = 0U;
      dimmer->phase = PWM_DIMMER_PHASE_MANUAL_UP;
      dimmer->tick = 0U;
      event = "SIM_SCENARIO_RESTART";
    }
  }

  compare = PwmDimmer_ApplyDuty(dimmer);
  AppLog_PrintTick(dimmer->tick,
                   PwmDimmer_ModeText(dimmer->mode),
                   event,
                   dimmer->duty_percent,
                   compare);
}

static uint32_t PwmDimmer_ApplyDuty(PwmDimmer_HandleTypeDef *dimmer)
{
  uint32_t compare = 0U;

  if ((dimmer == NULL) || (dimmer->pwm_timer == NULL))
  {
    return 0U;
  }

  if (dimmer->duty_percent > 100U)
  {
    dimmer->duty_percent = 100U;
  }

  compare = ((dimmer->period + 1U) * dimmer->duty_percent) / 100U;
  __HAL_TIM_SET_COMPARE(dimmer->pwm_timer, dimmer->pwm_channel, compare);
  PwmDimmer_UpdateDebugLeds(dimmer->duty_percent);

  return compare;
}

static void PwmDimmer_UpdateDebugLeds(uint8_t duty_percent)
{
  /* Індикатори показують діапазон поточної яскравості. */
  HAL_GPIO_WritePin(GPIOD,
                    GPIO_PIN_13,
                    (duty_percent >= 30U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOD,
                    GPIO_PIN_14,
                    (duty_percent >= 60U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOD,
                    GPIO_PIN_15,
                    (duty_percent >= 90U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static const char *PwmDimmer_ModeText(PwmDimmer_ModeTypeDef mode)
{
  if (mode == PWM_DIMMER_MODE_AUTO_FADE)
  {
    return "AUTO_FADE";
  }

  return "MANUAL_STEP";
}
