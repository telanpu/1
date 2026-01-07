/*
 * @Descripttion: 
 * @version: v1.1
 * @Author: holliot
 * @Date: 2024-08-06 11:22:47
 */
#ifndef _DDI_LED_H
#define	_DDI_LED_H
#include "stm32f4xx_hal.h" 
#include "main.h" 
//硬件电路设计为高电平灯灭，低电平有效
#define LED_RED_ON()          HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_RESET)
#define LED_RED_OFF()         HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_SET)
#define LED_RED_TOGGLE()      HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin)

#define LED_YELLOW_ON()       HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, GPIO_PIN_RESET)
#define LED_YELLOW_OFF()      HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, GPIO_PIN_SET)
#define LED_YELLOW_TOGGLE()   HAL_GPIO_TogglePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin)

#define LED_GREEN_ON()        HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_RESET)
#define LED_GREEN_OFF()       HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_SET)
#define LED_GREEN_TOGGLE()    HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin)

#endif /* __LED_H */
