#include "app.h"
#include "motor.h"
#include "servo.h"
#include "ultrasonic.h"

/* ---------- Tuning ---------- */
#define OBSTACLE_CM      20.0f
#define SERVO_MOVE_MS    150U   /* time for one small sweep step */
#define SERVO_LOOK_MS    350U   /* time for a large servo move */
#define TURN_MS          400U   /* how long to pivot when avoiding */
#define START_DELAY_MS   3000U

#define ANGLE_LEFT       30U
#define ANGLE_CENTER     90U
#define ANGLE_RIGHT      150U

/* Sweep while driving: left, center, right, center, repeat */
static const uint8_t sweep_angles[] = { 60U, 90U, 120U, 90U };
#define SWEEP_COUNT (sizeof(sweep_angles) / sizeof(sweep_angles[0]))

static uint32_t sweep_index = 0;

static float LookAt(uint8_t angle, uint32_t wait_ms)
{
    Servo_SetAngle(angle);
    HAL_Delay(wait_ms);
    return Ultrasonic_ReadCm();
}

static void WaitForButton(void)
{
    /* The button reads low when pressed. */
    while (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_SET)
    {
    }
}

/* Stop, look both ways, and pivot toward the side with more room. */
static void Evade(void)
{
    Motor_Stop();

    const float left_cm = LookAt(ANGLE_LEFT, SERVO_LOOK_MS);
    const float right_cm = LookAt(ANGLE_RIGHT, SERVO_LOOK_MS);

    Servo_SetAngle(ANGLE_CENTER);
    HAL_Delay(SERVO_LOOK_MS);

    if (left_cm > right_cm)
    {
        Motor_PivotLeft();
    }
    else
    {
        Motor_PivotRight();
    }
    HAL_Delay(TURN_MS);
    Motor_Stop();

    sweep_index = 0;
}

void App_Init(TIM_HandleTypeDef *echo_timer,
              TIM_HandleTypeDef *motor_timer,
              TIM_HandleTypeDef *servo_timer)
{
    if (Motor_Init(motor_timer) != HAL_OK ||
        Servo_Init(servo_timer) != HAL_OK ||
        Ultrasonic_Init(echo_timer) != HAL_OK)
    {
        Error_Handler();
    }

    WaitForButton();
    HAL_Delay(START_DELAY_MS);
}

void App_MainLoop(void)
{
    const float distance_cm = LookAt(sweep_angles[sweep_index], SERVO_MOVE_MS);
    sweep_index = (sweep_index + 1U) % SWEEP_COUNT;

    if (distance_cm <= OBSTACLE_CM)
    {
        Evade();
        /* The next sweep checks the new heading before driving again. */
        if (LookAt(ANGLE_CENTER, SERVO_MOVE_MS) <= OBSTACLE_CM)
        {
            return;
        }
    }

    Motor_Forward();
}
