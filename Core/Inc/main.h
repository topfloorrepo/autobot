#ifndef __MAIN_H
#define __MAIN_H

#include "stm32l4xx_hal.h"

/* ---------- Pinout ---------- */

/* Board button and LED */
#define B1_Pin              GPIO_PIN_13
#define B1_GPIO_Port        GPIOC
#define B1_EXTI_IRQn        EXTI15_10_IRQn
#define LD2_Pin             GPIO_PIN_5
#define LD2_GPIO_Port       GPIOA

/* ST-LINK serial port and debugger */
#define USART_TX_Pin        GPIO_PIN_2
#define USART_TX_GPIO_Port  GPIOA
#define USART_RX_Pin        GPIO_PIN_3
#define USART_RX_GPIO_Port  GPIOA
#define TMS_Pin             GPIO_PIN_13
#define TMS_GPIO_Port       GPIOA
#define TCK_Pin             GPIO_PIN_14
#define TCK_GPIO_Port       GPIOA
#define SWO_Pin             GPIO_PIN_3
#define SWO_GPIO_Port       GPIOB

/* Ultrasonic sensor */
#define TRIG_Pin            GPIO_PIN_8
#define TRIG_GPIO_Port      GPIOA
#define ECHO_Pin            GPIO_PIN_9
#define ECHO_GPIO_Port      GPIOA

/* Motor driver: direction and standby (all on GPIOB) */
#define MOTOR_GPIO_Port     GPIOB
#define AIN1_Pin            GPIO_PIN_4
#define AIN2_Pin            GPIO_PIN_5
#define BIN1_Pin            GPIO_PIN_0
#define BIN2_Pin            GPIO_PIN_1
#define STBY_Pin            GPIO_PIN_10

/* PWM pins are set up in stm32l4xx_hal_msp.c:
 *   PWMA = TIM2_CH1 (PA0), PWMB = TIM2_CH2 (PA1), servo = TIM3_CH1 */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);
void Error_Handler(void);

#endif /* __MAIN_H */
