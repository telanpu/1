#ifndef __THREAD_POOL_H
#define __THREAD_POOL_H
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "stdint.h"
#include "stdbool.h"


#define THREAD_POOL_MAX  3

extern QueueHandle_t Interval_xQueue;

void thread_pool_init(void);
void add_task_into_pool(void* (*task_fun)(void* arg,uint32_t time_ms), void* arg,uint32_t time_ms);
void add_TimerTask_into_pool(uint32_t id,uint8_t *buf_temp,uint32_t time_ms);


#endif
