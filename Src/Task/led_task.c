#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "led_task.h"
#include "hal_log.h"
#include "ddi_led.h"

void led_task(void const * argument)
{
	while (1)
	{
		LED_GREEN_ON();
		osDelay(600);
		LED_GREEN_OFF();
		osDelay(200);
		LED_GREEN_ON();
		osDelay(200);
		LED_GREEN_OFF();
		osDelay(200);
		LED_GREEN_ON();
		osDelay(200);
		LED_GREEN_OFF();
		osDelay(200);
		LED_GREEN_ON();
		osDelay(200);
	}
}
