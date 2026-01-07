#include "cmsis_os.h"
#include "stm32f4xx_hal.h"
#include "ddi_uart.h"
#include "string.h"
#include "ringbuf.h"
#include "queue.h"
#include "hal_log.h"
#include "usart.h"

extern DMA_HandleTypeDef hdma_uart4_rx;
extern DMA_HandleTypeDef hdma_uart4_tx;
extern DMA_HandleTypeDef hdma_uart5_rx;
extern DMA_HandleTypeDef hdma_uart5_tx;
extern DMA_HandleTypeDef hdma_usart1_rx;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern DMA_HandleTypeDef hdma_usart2_rx;
extern DMA_HandleTypeDef hdma_usart2_tx;
extern DMA_HandleTypeDef hdma_usart3_rx;
extern DMA_HandleTypeDef hdma_usart3_tx;
extern DMA_HandleTypeDef hdma_usart6_rx;
extern DMA_HandleTypeDef hdma_usart6_tx;

static uint8_t RxTemp_rs422_2;

ringbuf_t* p_debug_buf = NULL;
ringbuf_t* P_rs422_1buf = NULL;
ringbuf_t* P_rs422_2buf = NULL;
ringbuf_t* P_rs422_3buf = NULL;
ringbuf_t* P_rs422_4buf = NULL;
ringbuf_t* P_rf_buf = NULL;

static uint8_t RxBuffer_debug[DEBUG_RING_BUF_SIZE] = {0x00,};
static uint8_t RxRs422_1_debug[RS422_RING_BUF_SIZE] = {0x00,};
static uint8_t RxRs422_2_debug[RS422_RING_BUF_SIZE] = {0x00,};
static uint8_t RxRs422_3_debug[RS422_RING_BUF_SIZE] = {0x00,};
static uint8_t RxRs422_4_debug[RS422_RING_BUF_SIZE] = {0x00,};
static uint8_t RxRf_debug[RS422_RING_BUF_SIZE] = {0x00,};

static uint16_t RxCounter_debug = 0;
static uint16_t RxCounter_rs422_1 = 0;
static uint16_t RxCounter_rs422_2 = 0;
static uint16_t RxCounter_rs422_3 = 0;
static uint16_t RxCounter_rs422_4 = 0;
static uint16_t RxCounter_rf = 0;

SemaphoreHandle_t Debug_CountSem_Handle =NULL;
SemaphoreHandle_t Rs422_1_CountSem_Handle =NULL;
SemaphoreHandle_t Rs422_2_CountSem_Handle =NULL;
SemaphoreHandle_t Rs422_3_CountSem_Handle =NULL;
SemaphoreHandle_t Rs422_4_CountSem_Handle =NULL;
SemaphoreHandle_t Rf_CountSem_Handle =NULL;

void RS422_1_rx_mode(void)
{
    HAL_GPIO_WritePin(RS422_1_TEN_GPIO_Port, RS422_1_TEN_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(RS422_1_REN_GPIO_Port, RS422_1_REN_Pin, GPIO_PIN_RESET);
    return;
}

void RS422_1_tx_mode(void)
{
    HAL_GPIO_WritePin(RS422_1_TEN_GPIO_Port, RS422_1_TEN_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(RS422_1_REN_GPIO_Port, RS422_1_REN_Pin, GPIO_PIN_SET);
    return;
}

void RS422_2_rx_mode(void)
{
    HAL_GPIO_WritePin(RS422_2_TEN_GPIO_Port, RS422_2_TEN_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(RS422_2_REN_GPIO_Port, RS422_2_REN_Pin, GPIO_PIN_RESET);
    return;
}

void RS422_2_tx_mode(void)
{
    HAL_GPIO_WritePin(RS422_2_TEN_GPIO_Port, RS422_2_TEN_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(RS422_2_REN_GPIO_Port, RS422_2_REN_Pin, GPIO_PIN_SET);
    return;
}

void RS422_3_rx_mode(void)
{
    HAL_GPIO_WritePin(RS422_3_TEN_GPIO_Port, RS422_3_TEN_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(RS422_3_REN_GPIO_Port, RS422_3_REN_Pin, GPIO_PIN_RESET);
    return;
}

void RS422_3_tx_mode(void)
{
    HAL_GPIO_WritePin(RS422_3_TEN_GPIO_Port, RS422_3_TEN_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(RS422_3_REN_GPIO_Port, RS422_3_REN_Pin, GPIO_PIN_SET);
    return;
}

void RS422_4_rx_mode(void)
{
    HAL_GPIO_WritePin(RS422_4_TEN_GPIO_Port, RS422_4_TEN_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(RS422_4_REN_GPIO_Port, RS422_4_REN_Pin, GPIO_PIN_RESET);
    return;
}

void RS422_4_tx_mode(void)
{
    HAL_GPIO_WritePin(RS422_4_TEN_GPIO_Port, RS422_4_TEN_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(RS422_4_REN_GPIO_Port, RS422_4_REN_Pin, GPIO_PIN_SET);
    return;
}

void debug_uart_init(void)
{
	HAL_UART_Receive_DMA(&huart1,RxBuffer_debug,DEBUG_RING_BUF_SIZE);
	ringbuf_create(&p_debug_buf, DEBUG_RING_BUF_SIZE);
    return;
}
/**
 * @brief   debug usb send
 * @param   none
 * @return  none
 */
HAL_StatusTypeDef debug_uart_send(uint8_t *SendBuf, uint16_t Length) 
{
    HAL_StatusTypeDef status;
    //status = HAL_UART_Transmit_DMA(&huart1, SendBuf, Length);
    status = HAL_UART_Transmit(&huart1,SendBuf,Length,1000);
    return status;  // 实际状态需通过huart1.State获取
}

void rs422_1_init(void)
{
    RS422_1_rx_mode();
    ringbuf_create(&P_rs422_1buf, RS422_RING_BUF_SIZE);
	HAL_UART_Receive_DMA(&huart5,RxRs422_1_debug,RS422_RING_BUF_SIZE);
    return;
}

HAL_StatusTypeDef rs422_1_send(uint8_t *SendBuf, uint16_t Length)
{
    RS422_1_tx_mode();
    HAL_StatusTypeDef status;
    status = HAL_UART_Transmit(&huart5,SendBuf,Length,1000);
    RS422_1_rx_mode();
    return status;
}

void rs422_2_init(void)
{
    RS422_2_rx_mode();
	ringbuf_create(&P_rs422_2buf, RS422_RING_BUF_SIZE);
    HAL_UART_Receive_DMA(&huart2,RxRs422_2_debug,RS422_RING_BUF_SIZE);
    return;
}

HAL_StatusTypeDef rs422_2_send(uint8_t *SendBuf, uint16_t Length)
{
    RS422_2_tx_mode();
    HAL_StatusTypeDef status;
    status = HAL_UART_Transmit(&huart2,SendBuf,Length,1000);
    RS422_2_rx_mode();
    return status;
}
void rs422_3_init(void)
{
    RS422_3_rx_mode();
    ringbuf_create(&P_rs422_3buf, RS422_RING_BUF_SIZE);
	HAL_UART_Receive_DMA(&huart4,RxRs422_3_debug,RS422_RING_BUF_SIZE);
    return;
}

HAL_StatusTypeDef rs422_3_send(uint8_t *SendBuf, uint16_t Length)
{
    RS422_3_tx_mode();
    HAL_StatusTypeDef status;
    status = HAL_UART_Transmit(&huart4,SendBuf,Length,1000);
    RS422_3_rx_mode();
    return status;
}
void rs422_4_init(void)
{
    RS422_4_rx_mode();
    ringbuf_create(&P_rs422_4buf, RS422_RING_BUF_SIZE);
	HAL_UART_Receive_DMA(&huart3,RxRs422_4_debug,RS422_RING_BUF_SIZE);
    return;
}

HAL_StatusTypeDef rs422_4_send(uint8_t *SendBuf, uint16_t Length)
{
    RS422_4_tx_mode();
    HAL_StatusTypeDef status;
    status = HAL_UART_Transmit(&huart3,SendBuf,Length,1000);
    RS422_4_rx_mode();
    return status;
}

void rf_uart_init(void)
{
    ringbuf_create(&P_rf_buf, RF_RING_BUF_SIZE);
	HAL_UART_Receive_DMA(&huart6,RxRf_debug,RF_RING_BUF_SIZE);
    return;
}

HAL_StatusTypeDef rf_uart_send(uint8_t *SendBuf, uint16_t Length)
{
    HAL_StatusTypeDef status;
    status = HAL_UART_Transmit(&huart6,SendBuf,Length,1000);
    return status;
}

HAL_StatusTypeDef Rs422_send_data(RS422_Port_t port, uint8_t *SendBuf, uint16_t Length)
{
    HAL_StatusTypeDef status;
    switch(port)
    {
        case RS422_PORT1:
            status = rs422_1_send(SendBuf, Length);
            break;
        case RS422_PORT2:
            status = rs422_2_send(SendBuf, Length);
            break;
        case RS422_PORT3:
            status = rs422_3_send(SendBuf, Length);
            break;
        case RS422_PORT4:
            status = rs422_4_send(SendBuf, Length);
            break;
        default:
            LOG(ERROR,"RS422 port error");
            break;
    }
    return status;
}

/**
 * @brief   RxCpltCallback
 * @param   huart number
 * @return  none
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
        
    }
    else if(huart->Instance == USART2)
    {

    }
    else if(huart->Instance == USART3)
    {

    }
    else if(huart->Instance == UART4)
    {

    }
    else if(huart->Instance == UART5)
    {
    
    }
}
    

void DDI_Usart1_IRQHandler(void)
{
    if(__HAL_UART_GET_FLAG(&huart1, UART_FLAG_IDLE) == SET)
    {
		__HAL_UART_CLEAR_IDLEFLAG(&huart1);
		HAL_UART_DMAStop(&huart1);
		RxCounter_debug = DEBUG_RING_BUF_SIZE - __HAL_DMA_GET_COUNTER(&hdma_usart1_rx);
        if(RxCounter_debug > 0)
        {
            ringbuf_write(p_debug_buf, RxBuffer_debug, RxCounter_debug);
		    osSemaphoreRelease(Debug_CountSem_Handle);
            memset(RxBuffer_debug, 0, RxCounter_debug);
        }
		HAL_UART_Receive_DMA(&huart1,RxBuffer_debug,DEBUG_RING_BUF_SIZE);
    }
}

void DDI_Usart2_IRQHandler(void)//422-2
{
    if(__HAL_UART_GET_FLAG(&huart2, UART_FLAG_IDLE) == SET)
    {
		__HAL_UART_CLEAR_IDLEFLAG(&huart2);
		HAL_UART_DMAStop(&huart2);
		RxCounter_rs422_2 = RS422_RING_BUF_SIZE - __HAL_DMA_GET_COUNTER(&hdma_usart2_rx);
        if(RxCounter_rs422_2 > 0)
        {
            ringbuf_write(P_rs422_2buf, RxRs422_2_debug, RxCounter_rs422_2);
		    osSemaphoreRelease(Rs422_2_CountSem_Handle);
            memset(RxRs422_2_debug, 0, RxCounter_rs422_2);
        }
		HAL_UART_Receive_DMA(&huart2,RxRs422_2_debug,RS422_RING_BUF_SIZE);
    }
}

void DDI_Usart5_IRQHandler(void)//422-1
{
    if(__HAL_UART_GET_FLAG(&huart5, UART_FLAG_IDLE) == SET)
    {
		__HAL_UART_CLEAR_IDLEFLAG(&huart5);
		HAL_UART_DMAStop(&huart5);
		RxCounter_rs422_1 = RS422_RING_BUF_SIZE - __HAL_DMA_GET_COUNTER(&hdma_uart5_rx);
        if(RxCounter_rs422_1 > 0)
        {
            ringbuf_write(P_rs422_1buf, RxRs422_1_debug, RxCounter_rs422_1);
		    osSemaphoreRelease(Rs422_1_CountSem_Handle);
            memset(RxRs422_1_debug, 0, RxCounter_rs422_1);
        }
		HAL_UART_Receive_DMA(&huart5,RxRs422_1_debug,RS422_RING_BUF_SIZE);
    }
}

void DDI_Usart3_IRQHandler(void)//422-4
{
    if(__HAL_UART_GET_FLAG(&huart3, UART_FLAG_IDLE) == SET)
    {
		__HAL_UART_CLEAR_IDLEFLAG(&huart3);
		HAL_UART_DMAStop(&huart3);
		RxCounter_rs422_4 = RS422_RING_BUF_SIZE - __HAL_DMA_GET_COUNTER(&hdma_usart3_rx);
        if(RxCounter_rs422_4 > 0)
        {
            ringbuf_write(P_rs422_4buf, RxRs422_4_debug, RxCounter_rs422_4);
		    osSemaphoreRelease(Rs422_4_CountSem_Handle);
            memset(RxRs422_4_debug, 0, RxCounter_rs422_4);
        }
		HAL_UART_Receive_DMA(&huart3,RxRs422_4_debug,RS422_RING_BUF_SIZE);
    }
}

void DDI_Usart4_IRQHandler(void)//422-3
{
    if(__HAL_UART_GET_FLAG(&huart4, UART_FLAG_IDLE) == SET)
    {
		__HAL_UART_CLEAR_IDLEFLAG(&huart4);
		HAL_UART_DMAStop(&huart4);
		RxCounter_rs422_3 = RS422_RING_BUF_SIZE - __HAL_DMA_GET_COUNTER(&hdma_uart4_rx);
        if(RxCounter_rs422_3 > 0)
        {
            ringbuf_write(P_rs422_3buf, RxRs422_3_debug, RxCounter_rs422_3);
		    osSemaphoreRelease(Rs422_3_CountSem_Handle);
            memset(RxRs422_3_debug, 0, RxCounter_rs422_3);
        }
		HAL_UART_Receive_DMA(&huart4,RxRs422_3_debug,RS422_RING_BUF_SIZE);
    }
}

void DDI_Usart6_IRQHandler(void)//rf
{
    if(__HAL_UART_GET_FLAG(&huart6, UART_FLAG_IDLE) == SET)
    {
		__HAL_UART_CLEAR_IDLEFLAG(&huart6);
		HAL_UART_DMAStop(&huart6);
		RxCounter_rf = RF_RING_BUF_SIZE - __HAL_DMA_GET_COUNTER(&hdma_usart6_rx);
        if(RxCounter_rf > 0)
        {
            ringbuf_write(P_rf_buf, RxRf_debug, RxCounter_rf);
		    osSemaphoreRelease(Rf_CountSem_Handle);
            memset(RxRf_debug, 0, RxCounter_rf);
        }
		HAL_UART_Receive_DMA(&huart6,RxRf_debug,RS422_RING_BUF_SIZE);
    }
}