#ifndef MOTOR_H
#define MOTOR_H

#include "main.h"

HAL_StatusTypeDef Motor_Init(TIM_HandleTypeDef *timer);
void Motor_Forward(void);
void Motor_PivotLeft(void);
void Motor_PivotRight(void);
void Motor_Stop(void);

#endif /* MOTOR_H */
