#ifndef SERVO_H
#define SERVO_H

#include "main.h"

/* Pulse widths in microseconds. Adjust to match your servo. */
#define SERVO_MIN_US     1000U   /* 0 degrees */
#define SERVO_CENTER_US  1500U   /* 90 degrees */
#define SERVO_MAX_US     2000U   /* 180 degrees */

HAL_StatusTypeDef Servo_Init(TIM_HandleTypeDef *timer);
void Servo_SetAngle(uint8_t angle);

#endif /* SERVO_H */
