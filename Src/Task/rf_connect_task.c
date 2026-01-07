#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "rf_connect_task.h"
#include "ddi_uart.h"
#include "hal_log.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ringbuf.h"
#include "project_conf.h"
#include "ddi_esp8266.h"


void rf_connect_task(void const * argument)
{
	ddi_esp8266_init();
	
	while(1)
	{
		
	}
}
