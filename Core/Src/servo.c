#include "servo.h"

static TIM_HandleTypeDef *servo_timer;

HAL_StatusTypeDef Servo_Init(TIM_HandleTypeDef *timer)
{
    servo_timer = timer;
    Servo_SetAngle(90U);
    return HAL_TIM_PWM_Start(servo_timer, TIM_CHANNEL_1);
}

void Servo_SetAngle(uint8_t angle)
{
    if (angle > 180U)
    {
        angle = 180U;
    }

    /* Two halves, so the center stays correct if the limits are uneven. */
    uint32_t pulse_us;
    if (angle <= 90U)
    {
        pulse_us = SERVO_MIN_US + (SERVO_CENTER_US - SERVO_MIN_US) * angle / 90U;
    }
    else
    {
        pulse_us = SERVO_CENTER_US + (SERVO_MAX_US - SERVO_CENTER_US) * (angle - 90U) / 90U;
    }
    __HAL_TIM_SET_COMPARE(servo_timer, TIM_CHANNEL_1, pulse_us);
}
