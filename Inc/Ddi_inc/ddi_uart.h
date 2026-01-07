#ifndef _DDI_RS485_H
#define _DDI_RS485_H

#include "stdint.h"
#include "main.h"
#include "cmsis_os.h"
#include "ringbuf.h"

#define DEBUG_RING_BUF_SIZE 128
#define RS422_RING_BUF_SIZE 256
#define RF_RING_BUF_SIZE 256

typedef enum
{
    RS422_PORT1 = 0,
    RS422_PORT2,
    RS422_PORT3,
    RS422_PORT4
}RS422_Port_t;

void debug_uart_init(void);

HAL_StatusTypeDef debug_uart_send(uint8_t *SendBuf, uint16_t Length);

void rs422_1_init(void);

HAL_StatusTypeDef rs422_1_send(uint8_t *SendBuf, uint16_t Length);

void rs422_2_init(void);

HAL_StatusTypeDef rs422_2_send(uint8_t *SendBuf, uint16_t Length);

void rs422_3_init(void);

HAL_StatusTypeDef rs422_3_send(uint8_t *SendBuf, uint16_t Length);

void rs422_4_init(void);

HAL_StatusTypeDef rs422_4_send(uint8_t *SendBuf, uint16_t Length);

void rf_uart_init(void);

HAL_StatusTypeDef rf_uart_send(uint8_t *SendBuf, uint16_t Length);

HAL_StatusTypeDef Rs422_send_data(RS422_Port_t port, uint8_t *SendBuf, uint16_t Length);

void DDI_Usart1_IRQHandler(void);

void DDI_Usart2_IRQHandler(void);

void DDI_Usart5_IRQHandler(void);

void DDI_Usart3_IRQHandler(void);

void DDI_Usart4_IRQHandler(void);

void DDI_Usart6_IRQHandler(void);

#endif




