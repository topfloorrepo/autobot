#ifndef APP_H
#define APP_H

#include "main.h"

/* Set up the hardware drivers, then wait for the blue button. */
void App_Init(TIM_HandleTypeDef *echo_timer,
              TIM_HandleTypeDef *motor_timer,
              TIM_HandleTypeDef *servo_timer);

/* One step of the sweep. Call forever. */
void App_MainLoop(void);

#endif /* APP_H */
