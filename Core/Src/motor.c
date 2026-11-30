#include "motor.h"
#include <stdbool.h>

#define DRIVE_DUTY       45     /* percent */
#define TURN_DUTY        45
#define KICK_DUTY        100    /* short full-power start to overcome friction */
#define KICK_MS          150U

/* Motor A is left, B is right. Use -1 to flip a motor's direction. */
#define MOTOR_A_FORWARD  -1
#define MOTOR_B_FORWARD  -1

static TIM_HandleTypeDef *motor_timer;
static bool driving_forward = false;

/* speed is -100 to 100; the sign sets the direction */
static void SetMotor(uint32_t channel, uint16_t in1, uint16_t in2, int speed)
{
    const uint32_t period = __HAL_TIM_GET_AUTORELOAD(motor_timer) + 1U;
    const uint32_t duty = (uint32_t)(speed >= 0 ? speed : -speed);

    HAL_GPIO_WritePin(MOTOR_GPIO_Port, in1, speed > 0 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR_GPIO_Port, in2, speed < 0 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    __HAL_TIM_SET_COMPARE(motor_timer, channel, period * duty / 100U);
}

static void SetBoth(int left, int right)
{
    SetMotor(TIM_CHANNEL_1, AIN1_Pin, AIN2_Pin, left * MOTOR_A_FORWARD);
    SetMotor(TIM_CHANNEL_2, BIN1_Pin, BIN2_Pin, right * MOTOR_B_FORWARD);
    HAL_GPIO_WritePin(MOTOR_GPIO_Port, STBY_Pin, GPIO_PIN_SET);
}

HAL_StatusTypeDef Motor_Init(TIM_HandleTypeDef *timer)
{
    motor_timer = timer;
    Motor_Stop();

    if (HAL_TIM_PWM_Start(timer, TIM_CHANNEL_1) != HAL_OK)
    {
        return HAL_ERROR;
    }
    return HAL_TIM_PWM_Start(timer, TIM_CHANNEL_2);
}

void Motor_Forward(void)
{
    if (driving_forward)
    {
        return;
    }
    SetBoth(KICK_DUTY, KICK_DUTY);
    HAL_Delay(KICK_MS);
    SetBoth(DRIVE_DUTY, DRIVE_DUTY);
    driving_forward = true;
}

void Motor_PivotLeft(void)
{
    Motor_Stop();
    SetBoth(-TURN_DUTY, TURN_DUTY);
}

void Motor_PivotRight(void)
{
    Motor_Stop();
    SetBoth(TURN_DUTY, -TURN_DUTY);
}

void Motor_Stop(void)
{
    HAL_GPIO_WritePin(MOTOR_GPIO_Port, STBY_Pin, GPIO_PIN_RESET);
    SetMotor(TIM_CHANNEL_1, AIN1_Pin, AIN2_Pin, 0);
    SetMotor(TIM_CHANNEL_2, BIN1_Pin, BIN2_Pin, 0);
    driving_forward = false;
}
