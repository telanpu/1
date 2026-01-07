#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "uartdebug_task.h"
#include "ddi_uart.h"
#include "hal_log.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ringbuf.h"
#include "project_conf.h"

extern ringbuf_t* p_debug_buf;
extern SemaphoreHandle_t Debug_CountSem_Handle;

void uart_debug_task(void const * argument)
{
	#define AT_CMD_RECEIVE_BUF		128
	uint8_t rx_date_buf[AT_CMD_RECEIVE_BUF] = {0};
	debug_uart_init();
	
	osSemaphoreDef(myBinarySemDebugUart);
    Debug_CountSem_Handle = osSemaphoreCreate(osSemaphore(myBinarySemDebugUart),SEM_COUNT_DEBUG);

	while(1)
	{
		osSemaphoreWait(Debug_CountSem_Handle,osWaitForever);
		if (ringbuf_elements(p_debug_buf) > 0)
		{
			uint16_t len = ringbuf_read(p_debug_buf, rx_date_buf);
			LOG(INFO,"%s: USART1 RECV %d date:%s\r\n", __func__, len, rx_date_buf);
			#if 0
			osDelay(500);
			for(int i=0;i<len;i++)
			{
				PRINT_DEBUG("%02x ",rx_date_buf[i]);
			}
			PRINT_DEBUG("\r\n");
			#endif
			if(strncmp((char *)rx_date_buf, "AT", strlen("AT")) == 0)//AT指令
			{
				//handle_at_command(rx_date_buf, len);
			}	
			debug_uart_send(rx_date_buf, len);
		}
		memset(rx_date_buf, 0, sizeof(rx_date_buf));
	}
}
