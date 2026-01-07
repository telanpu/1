#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "rf_recv_task.h"
#include "ddi_uart.h"
#include "hal_log.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ringbuf.h"
#include "project_conf.h"

#define MAX_RF_BUF		128

extern ringbuf_t* P_rf_buf;

extern SemaphoreHandle_t Rf_CountSem_Handle;

void rf_recv_task(void const * argument)
{
	uint8_t rx_date_buf[MAX_RF_BUF] = {0};
	rf_uart_init();
	
	osSemaphoreDef(myBinarySemRF);
    Rf_CountSem_Handle = osSemaphoreCreate(osSemaphore(myBinarySemRF),SEM_COUNT_RF);

	while(1)
	{
		osSemaphoreWait(Rf_CountSem_Handle,osWaitForever);
		
		if (ringbuf_elements(P_rf_buf) > 0)
		{
			uint16_t len = ringbuf_read(P_rf_buf, rx_date_buf);
			LOG(INFO,"%s: RF RECV %d date:%s\r\n", __func__, len, rx_date_buf);
			#if 0
			osDelay(500);
			for(int i=0;i<len;i++)
			{
				PRINT_DEBUG("%02x ",rx_date_buf[i]);
			}
			PRINT_DEBUG("\r\n");
			#endif
		}
		memset(rx_date_buf, 0, sizeof(rx_date_buf));
	}
}
