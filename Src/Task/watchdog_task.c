#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "hal_log.h"
#include "iwdg.h"
#include "watchdog_task.h"
#include "ddi_led.h"

extern void soft_wdg_feed_dog(void);

volatile static bool feed_dog = true;

/** @brief LED任务
  * @param 
  * @retval
  */
void watchdog_task(void const * argument)
{
	while(1)
	{
		soft_wdg_feed_dog();
		LED_RED_TOGGLE();

		osDelay(1000);
	}
}
