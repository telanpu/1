/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define RS422_2_REN_Pin GPIO_PIN_2
#define RS422_2_REN_GPIO_Port GPIOE
#define LED_RED_Pin GPIO_PIN_3
#define LED_RED_GPIO_Port GPIOE
#define LED_YELLOW_Pin GPIO_PIN_4
#define LED_YELLOW_GPIO_Port GPIOE
#define LED_GREEN_Pin GPIO_PIN_5
#define LED_GREEN_GPIO_Port GPIOE
#define DI_1_Pin GPIO_PIN_6
#define DI_1_GPIO_Port GPIOE
#define DI_2_Pin GPIO_PIN_13
#define DI_2_GPIO_Port GPIOC
#define DI_3_Pin GPIO_PIN_14
#define DI_3_GPIO_Port GPIOC
#define DI_4_Pin GPIO_PIN_0
#define DI_4_GPIO_Port GPIOC
#define DI_5_Pin GPIO_PIN_2
#define DI_5_GPIO_Port GPIOC
#define DI_6_Pin GPIO_PIN_3
#define DI_6_GPIO_Port GPIOC
#define RS422_3_TEN_Pin GPIO_PIN_5
#define RS422_3_TEN_GPIO_Port GPIOA
#define RS422_3_REN_Pin GPIO_PIN_6
#define RS422_3_REN_GPIO_Port GPIOA
#define RS422_4_REN_Pin GPIO_PIN_1
#define RS422_4_REN_GPIO_Port GPIOB
#define RS422_4_TEN_Pin GPIO_PIN_7
#define RS422_4_TEN_GPIO_Port GPIOE
#define RS422_4_TX_Pin GPIO_PIN_8
#define RS422_4_TX_GPIO_Port GPIOD
#define RS422_4_RX_Pin GPIO_PIN_9
#define RS422_4_RX_GPIO_Port GPIOD
#define EEPROM_SDA_Pin GPIO_PIN_11
#define EEPROM_SDA_GPIO_Port GPIOD
#define EEPROM_SCL_Pin GPIO_PIN_12
#define EEPROM_SCL_GPIO_Port GPIOD
#define WIFI_UART_TX_Pin GPIO_PIN_6
#define WIFI_UART_TX_GPIO_Port GPIOC
#define WIFI_UART_RX_Pin GPIO_PIN_7
#define WIFI_UART_RX_GPIO_Port GPIOC
#define WIFI_DOWNOAD_MODE_Pin GPIO_PIN_8
#define WIFI_DOWNOAD_MODE_GPIO_Port GPIOC
#define WIFI_POWER_Pin GPIO_PIN_9
#define WIFI_POWER_GPIO_Port GPIOC
#define DEBUG_UART_TX_Pin GPIO_PIN_9
#define DEBUG_UART_TX_GPIO_Port GPIOA
#define DEBUG_UART_RX_Pin GPIO_PIN_10
#define DEBUG_UART_RX_GPIO_Port GPIOA
#define RS422_3_TX_Pin GPIO_PIN_10
#define RS422_3_TX_GPIO_Port GPIOC
#define RS422_3_RX_Pin GPIO_PIN_11
#define RS422_3_RX_GPIO_Port GPIOC
#define RS422_1_TX_Pin GPIO_PIN_12
#define RS422_1_TX_GPIO_Port GPIOC
#define RS422_1_TEN_Pin GPIO_PIN_0
#define RS422_1_TEN_GPIO_Port GPIOD
#define RS422_1_REN_Pin GPIO_PIN_1
#define RS422_1_REN_GPIO_Port GPIOD
#define RS422_1_RX_Pin GPIO_PIN_2
#define RS422_1_RX_GPIO_Port GPIOD
#define DO_6_Pin GPIO_PIN_4
#define DO_6_GPIO_Port GPIOD
#define RS422_2_TX_Pin GPIO_PIN_5
#define RS422_2_TX_GPIO_Port GPIOD
#define RS422_2_RX_Pin GPIO_PIN_6
#define RS422_2_RX_GPIO_Port GPIOD
#define DO_5_Pin GPIO_PIN_3
#define DO_5_GPIO_Port GPIOB
#define DO_4_Pin GPIO_PIN_4
#define DO_4_GPIO_Port GPIOB
#define DO_3_Pin GPIO_PIN_5
#define DO_3_GPIO_Port GPIOB
#define DO_2_Pin GPIO_PIN_6
#define DO_2_GPIO_Port GPIOB
#define DO_1_Pin GPIO_PIN_7
#define DO_1_GPIO_Port GPIOB
#define CAN_SLEEP_Pin GPIO_PIN_0
#define CAN_SLEEP_GPIO_Port GPIOE
#define RS422_2_TEN_Pin GPIO_PIN_1
#define RS422_2_TEN_GPIO_Port GPIOE
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
