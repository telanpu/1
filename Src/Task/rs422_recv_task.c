#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "rs422_recv_task.h"
#include "ddi_uart.h"
#include "hal_log.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ringbuf.h"
#include "project_conf.h"

#define MAX_RECEIVE_BUF		128

extern ringbuf_t* P_rs422_1buf;
extern ringbuf_t* P_rs422_2buf;
extern ringbuf_t* P_rs422_3buf;
extern ringbuf_t* P_rs422_4buf;

extern SemaphoreHandle_t Rs422_1_CountSem_Handle;
extern SemaphoreHandle_t Rs422_2_CountSem_Handle;
extern SemaphoreHandle_t Rs422_3_CountSem_Handle;
extern SemaphoreHandle_t Rs422_4_CountSem_Handle;

void rs422_1_recv_task(void const * argument)
{
	uint8_t rx_date_buf[MAX_RECEIVE_BUF] = {0};
	rs422_1_init();
	
	osSemaphoreDef(myBinarySemRs422_1);
    Rs422_1_CountSem_Handle = osSemaphoreCreate(osSemaphore(myBinarySemRs422_1),SEM_COUNT_422_RECEIVE);

	while(1)
	{
		osSemaphoreWait(Rs422_1_CountSem_Handle,osWaitForever);
		
		if (ringbuf_elements(P_rs422_1buf) > 0)
		{
			uint16_t len = ringbuf_read(P_rs422_1buf, rx_date_buf);
			LOG(INFO,"%s: RS422_1 RECV %d date:%s\r\n", __func__, len, rx_date_buf);
			#if 0
			osDelay(500);
			for(int i=0;i<len;i++)
			{
				PRINT_DEBUG("%02x ",rx_date_buf[i]);
			}
			PRINT_DEBUG("\r\n");
			#endif
			rs422_1_send(rx_date_buf, len);
		}
		memset(rx_date_buf, 0, sizeof(rx_date_buf));
	}
}

void rs422_2_recv_task(void const * argument)
{
	uint8_t rx_date_buf[MAX_RECEIVE_BUF] = {0};
	rs422_2_init();
	
	osSemaphoreDef(myBinarySemRs422_2);
    Rs422_2_CountSem_Handle = osSemaphoreCreate(osSemaphore(myBinarySemRs422_2),SEM_COUNT_422_RECEIVE);

	while(1)
	{
		osSemaphoreWait(Rs422_2_CountSem_Handle,osWaitForever);
		
		if (ringbuf_elements(P_rs422_2buf) > 0)
		{
			uint16_t len = ringbuf_read(P_rs422_2buf, rx_date_buf);
			LOG(INFO,"%s: RS422_2 RECV %d date:%s\r\n", __func__, len, rx_date_buf);
			#if 0
			osDelay(500);
			for(int i=0;i<len;i++)
			{
				PRINT_DEBUG("%02x ",rx_date_buf[i]);
			}
			PRINT_DEBUG("\r\n");
			#endif
			rs422_2_send(rx_date_buf, len);
		}
		memset(rx_date_buf, 0, sizeof(rx_date_buf));
	}
}

void rs422_3_recv_task(void const * argument)
{
	uint8_t rx_date_buf[MAX_RECEIVE_BUF] = {0};
	rs422_3_init();
	
	osSemaphoreDef(myBinarySemRs422_3);
    Rs422_3_CountSem_Handle = osSemaphoreCreate(osSemaphore(myBinarySemRs422_3),SEM_COUNT_422_RECEIVE);

	while(1)
	{
		osSemaphoreWait(Rs422_3_CountSem_Handle,osWaitForever);
		
		if (ringbuf_elements(P_rs422_3buf) > 0)
		{
			uint16_t len = ringbuf_read(P_rs422_3buf, rx_date_buf);
			LOG(INFO,"%s: RS422_3 RECV %d date:%s\r\n", __func__, len, rx_date_buf);
			#if 0
			osDelay(500);
			for(int i=0;i<len;i++)
			{
				PRINT_DEBUG("%02x ",rx_date_buf[i]);
			}
			PRINT_DEBUG("\r\n");
			#endif
			rs422_3_send(rx_date_buf, len);
		}
		memset(rx_date_buf, 0, sizeof(rx_date_buf));
	}
}

void rs422_4_recv_task(void const * argument)
{
	uint8_t rx_date_buf[MAX_RECEIVE_BUF] = {0};
	rs422_4_init();
	
	osSemaphoreDef(myBinarySemRs422_4);
    Rs422_4_CountSem_Handle = osSemaphoreCreate(osSemaphore(myBinarySemRs422_4),SEM_COUNT_422_RECEIVE);

	while(1)
	{
		osSemaphoreWait(Rs422_4_CountSem_Handle,osWaitForever);
		if (ringbuf_elements(P_rs422_4buf) > 0)
		{
			uint16_t len = ringbuf_read(P_rs422_4buf, rx_date_buf);
			LOG(INFO,"%s: RS422_4 RECV %d date:%s\r\n", __func__, len, rx_date_buf);
			#if 0
			osDelay(500);
			for(int i=0;i<len;i++)
			{
				PRINT_DEBUG("%02x ",rx_date_buf[i]);
			}
			PRINT_DEBUG("\r\n");
			#endif
			rs422_4_send(rx_date_buf, len);
		}
		memset(rx_date_buf, 0, sizeof(rx_date_buf));
	}
}
