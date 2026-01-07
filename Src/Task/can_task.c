#include "can_task.h"
#include "ddi_tja1042t.h"
#include "hal_can.h"
#include "ringbuf.h"
#include "cmsis_os.h"
#include "string.h"
#include "hal_log.h"



void can_recv_task(void const * argument)
{
	while(1)
	{
		osDelay(5000);
	}
}

