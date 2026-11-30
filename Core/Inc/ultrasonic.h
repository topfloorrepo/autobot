#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "main.h"

/* Returned when there is no usable echo. */
#define ULTRASONIC_NO_OBJECT 999.0f

/* timer must count 1 per microsecond and have a period of at least 30 ms. */
HAL_StatusTypeDef Ultrasonic_Init(TIM_HandleTypeDef *timer);

/* Send one ping and poll for the echo. Allow about 60 ms between calls. */
float Ultrasonic_ReadCm(void);

#endif /* ULTRASONIC_H */
