/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MB_MASTER_PROCESS_H
#define __MB_MASTER_PROCESS_H
  /* Includes ------------------------------------------------------------------*/
#include "stdint.h"
/* USER CODE BEGIN Includes */
//modbus处理过程中使用到的头文件

/* USER CODE END Includes */

/* Private define ------------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

uint8_t Modbus_Master_RB_Initialize(void);
uint8_t Modbus_Master_Rece_Flush(uint8_t port);
uint8_t Modbus_Master_Rece_Available(uint8_t port);
uint8_t Modbus_Master_GetByte(uint8_t  *getbyte);
uint8_t Modbus_Master_Rece_Handler(uint8_t port,uint8_t ch);
uint8_t Modbus_Master_Read(uint8_t port);
uint8_t Modbus_Master_Write(uint8_t port,uint8_t *buf,uint8_t length);
uint32_t Modbus_Master_Millis(void);
#endif 
/********END OF FILE****/
