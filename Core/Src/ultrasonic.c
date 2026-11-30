#include "ultrasonic.h"

#define TRIGGER_US   11U       /* sensor needs at least 10 us */
#define TIMEOUT_US   30000U

static TIM_HandleTypeDef *us_timer;

/* Microseconds since start. Handles one timer wrap. */
static uint32_t ElapsedUs(uint32_t start)
{
    const uint32_t now = __HAL_TIM_GET_COUNTER(us_timer);
    const uint32_t period = __HAL_TIM_GET_AUTORELOAD(us_timer) + 1U;
    return (now >= start) ? now - start : period - start + now;
}

static GPIO_PinState ReadEcho(void)
{
    return HAL_GPIO_ReadPin(ECHO_GPIO_Port, ECHO_Pin);
}

HAL_StatusTypeDef Ultrasonic_Init(TIM_HandleTypeDef *timer)
{
    us_timer = timer;

    /* Poll the echo pin as a plain input (no input capture or interrupt). */
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = ECHO_Pin;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(ECHO_GPIO_Port, &gpio);

    return HAL_TIM_Base_Start(us_timer);
}

float Ultrasonic_ReadCm(void)
{
    /* Previous echo still high, so don't start a new ping. */
    if (ReadEcho() == GPIO_PIN_SET)
    {
        return ULTRASONIC_NO_OBJECT;
    }

    /* Trigger pulse */
    HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_SET);
    uint32_t start = __HAL_TIM_GET_COUNTER(us_timer);
    while (ElapsedUs(start) < TRIGGER_US)
    {
    }
    HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_RESET);

    /* Wait for echo to go high */
    start = __HAL_TIM_GET_COUNTER(us_timer);
    while (ReadEcho() == GPIO_PIN_RESET)
    {
        if (ElapsedUs(start) >= TIMEOUT_US)
        {
            return ULTRASONIC_NO_OBJECT;
        }
    }

    /* Measure how long it stays high */
    start = __HAL_TIM_GET_COUNTER(us_timer);
    while (ReadEcho() == GPIO_PIN_SET)
    {
        if (ElapsedUs(start) >= TIMEOUT_US)
        {
            return ULTRASONIC_NO_OBJECT;
        }
    }

    return (float)ElapsedUs(start) / 58.0f;
}
