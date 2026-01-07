#ifndef _WATCHDOG_TASK_H
#define _WATCHDOG_TASK_H

#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "stdint.h"
#include "stdbool.h"

void watchdog_task(void const * argument);

#endif
