#include "stm32f4xx_hal.h"
#include "hal_log.h"
#include "string.h"

log_level_e log_level = LOG_LEVEL_DEBUG;

void log_init(uint8_t *data)
{
	if(strncmp((const char*)data,"ERROR",5) == 0 || strncmp((const char*)data,"error",5) == 0)
			{
				log_level = LOG_LEVEL_ERROR;
				LOG(ERROR,"Tip: The log_lovel is set to LOG_LEVEL_ERROR \n");
			}	
			else if(strncmp((const char*)data,"WARN",4) == 0 || strncmp((const char*)data,"warn",4) == 0)
			{
				log_level = LOG_LEVEL_WARN;
				LOG(WARN,"Tip: The log_lovel is set to LOG_LEVEL_WARN \n");
			}	
			else if(strncmp((const char*)data,"INFO",4) == 0 || strncmp((const char*)data,"info",4) == 0)
			{
				log_level = LOG_LEVEL_INFO;
				LOG(INFO,"Tip: The log_lovel is set to LOG_LEVEL_INFO \n");
			}
			else if(strncmp((const char*)data,"DEBUG",5) == 0 || strncmp((const char*)data,"debug",5) == 0)
			{
				log_level = LOG_LEVEL_DEBUG;
				LOG(INFO,"Tip: The log_lovel is set to LOG_LEVEL_DEBUG \n");
			}
			else if(!strcmp((char *)data, "print")){

			}
			
}
