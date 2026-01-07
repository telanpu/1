#include "cmsis_os.h"
#include "stm32f4xx_hal.h"
#include "ddi_uart.h"
#include "string.h"
#include "hal_log.h"
#include "ddi_esp8266.h"
void ddi_esp8266_init(void)
{
	HAL_GPIO_WritePin(WIFI_POWER_GPIO_Port,WIFI_POWER_Pin,GPIO_PIN_SET);
}
