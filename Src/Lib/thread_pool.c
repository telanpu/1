/**
 * @file threadPool.c
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2021-09-26
 * 
 * @copyright Copyright (c) 2021
 * 
 */
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
//#include "arch.h"
#include "stdlib.h"
#include "string.h"
#include "thread_pool.h"
#include "hal_log.h"


typedef struct gw_task
{
	void* (*task_fun)(void* arg,uint32_t time_ms); //task callback function
	void* arg; /* task callback function argument */
	uint32_t time_ms;
	struct gw_task *next; 
} gw_task_t;

/* thread pool */
typedef struct thread_pool
{
	SemaphoreHandle_t queue_lock;             /*互斥锁*/
	
	SemaphoreHandle_t xSem[THREAD_POOL_MAX];  /*信号量*/

	gw_task_t* queue_head;  /* task queue */
	uint8_t shutdown; /* This flag determine whether shutdown the thread pool or not */
	uint8_t max_thread_num; /* the max thread count which the thread pool contained. */
	uint8_t cur_queue_size;       /* the number of current waiting/pending task */
	
	TaskHandle_t taskhandler[THREAD_POOL_MAX]; /* 任务句柄 */	
}thread_pool_t;

/*-----------------------------------------------*/
thread_pool_t* gw_thread_pool = NULL;
static TimerHandle_t pool_time_handle[34];
void ThreadPool_Task(void const * argument);
QueueHandle_t Interval_xQueue = NULL;
/*------------------*/
struct interval_msg_t
{
    uint32_t id;
    uint8_t  buf[18];
};
struct interval_msg_t interval_msg_list[34];
/*------------------*/
/*-----------------------------------------------*/

/*初始化*/
void thread_pool_init(void)
{
	if(NULL != gw_thread_pool)
	{
		LOG(ERROR,"ERROR: re-init thread pool is rejected.\n");
		return;
	}
	gw_thread_pool = (thread_pool_t*)malloc(sizeof(thread_pool_t));
	gw_thread_pool->queue_lock = xSemaphoreCreateMutex();
	gw_thread_pool->queue_head = NULL;
	gw_thread_pool->max_thread_num = THREAD_POOL_MAX;
	gw_thread_pool->cur_queue_size = 0;
	gw_thread_pool->shutdown = 0;
	
	uint8_t i = 0;
	for(i = 0; i < THREAD_POOL_MAX; i++)
	{
		/*任务创建*/
		osThreadDef(thread_test, ThreadPool_Task, osPriorityHigh, 0, 128);
    	gw_thread_pool->taskhandler[i] = osThreadCreate(osThread(thread_test), NULL);
		
		/*信号量*/
		osSemaphoreDef(BinarySem);
    	gw_thread_pool->xSem[i] = osSemaphoreCreate(osSemaphore(BinarySem), 1);
	}
	
	Interval_xQueue = xQueueCreate(3, sizeof(struct interval_msg_t));

}

/* add task to thread pool */
static int pool_add_task(void* (*task_fun)(void* arg,uint32_t time_ms), void* arg,uint32_t time_ms)
{
	/* add a new task in the tail of task queue */
	gw_task_t* new_task = (gw_task_t*)malloc(sizeof(gw_task_t));
	new_task->task_fun = task_fun;
	new_task->arg = arg;
	new_task->time_ms = time_ms;
	new_task->next = NULL;
	
	osMutexWait(gw_thread_pool->queue_lock, osWaitForever);
	gw_task_t* header = gw_thread_pool->queue_head;

	if(header != NULL)
	{
		while(header->next != NULL) //found the tail of task queue
			header = header->next;
		header->next = new_task;
	}
	else
	{
		gw_thread_pool->queue_head = new_task;
	}
	
	configASSERT(gw_thread_pool->queue_head != NULL);
	gw_thread_pool->cur_queue_size++;
	osMutexRelease(gw_thread_pool->queue_lock);
	
	//pthread_cond_signal(&(gw_thread_pool->queue_ready));
	
	return 0;
}
int thread_pool_destroy(void)
{
	if(gw_thread_pool->shutdown)
		return -1;
	gw_thread_pool->shutdown = 1;
	//pthread_cond_broadcast(&(gw_thread_pool->queue_ready));

	uint8_t i;
	for(i = 0; i < gw_thread_pool->max_thread_num; i++)
		vTaskDelete(gw_thread_pool->taskhandler[i]);

	while(gw_thread_pool->queue_head != NULL)
	{
		gw_task_t* head = gw_thread_pool->queue_head;
		gw_thread_pool->queue_head = gw_thread_pool->queue_head->next;
		free(head);
	}

	osMutexRelease(gw_thread_pool->queue_lock);
	//pthread_cond_destroy(&(gw_thread_pool->queue_ready));

	free(gw_thread_pool);

	gw_thread_pool=NULL;
	return 0;
}
/*-获取任务句柄-*/
static uint8_t threadpool_get_task_index(TaskHandle_t handle)
{
	for (uint8_t i = 0; i < THREAD_POOL_MAX; i++)
	{
		if (gw_thread_pool->taskhandler[i] == handle)
			return i;
	}
	return 0;
}
/** @brief ThreadPool_Task
  * @note  函数任务名相同，根据任务句柄来区分
  */
void ThreadPool_Task(void const * argument)
{

	uint8_t index = threadpool_get_task_index(xTaskGetCurrentTaskHandle());

	start:	/*防止初始化 信号量第一次直接运行*/
	
	while(1)
  	{
		if(osSemaphoreWait(gw_thread_pool->xSem[index], portMAX_DELAY) == osOK)
		{
			if(gw_thread_pool->cur_queue_size == 0 && !gw_thread_pool->shutdown)
      		{
				goto start;
			}
			osMutexWait(gw_thread_pool->queue_lock, osWaitForever);
			
			
			if(gw_thread_pool->shutdown)/* go to destroy thread pool */
			{
				osMutexRelease(gw_thread_pool->queue_lock); //Note: release the lock before return
				LOG(DEBUG,"thread 0x%x will exit.\n", index);
			}
			
			configASSERT(gw_thread_pool->cur_queue_size != 0 );
			configASSERT(gw_thread_pool->queue_head != NULL);
			
			gw_thread_pool->cur_queue_size--;
			gw_task_t* task = gw_thread_pool->queue_head; //fetch a task to do from the queue head.
			gw_thread_pool->queue_head = task->next;
			osMutexRelease(gw_thread_pool->queue_lock);

			(*(task->task_fun))(task->arg,task->time_ms);/* execute task */
			
			LOG(DEBUG,"cur_queue_size = %d\n", gw_thread_pool->cur_queue_size);
			free(task);
			task = NULL;
		}
	}
}

/*定时器回调函数*/
static void pool_task_tim_callback(TimerHandle_t xTimer)
{
	uint32_t ulTimerID;
	ulTimerID = (uint32_t)pvTimerGetTimerID(xTimer);
	
	/*给出通知*/
	xQueueSend(Interval_xQueue,interval_msg_list[ulTimerID].buf,0);
	
	interval_msg_list[ulTimerID].id = 0;
	xTimerDelete(pool_time_handle[ulTimerID],0);
}

/*创建软件定时器组*/
void *timer_create_task(void * temp_id,uint32_t time_ms)
{
	uint32_t re_id ;
	re_id = (uint32_t)temp_id;
	
	if(time_ms > 0)
  	{
#if 0
		/*直接调用延时函数  osDelay(1000);*/
		osDelay(time_ms);
		printf("osDelay(testtest1);\r\n");		
#else
		/*开启定时器任务*/
    if(interval_msg_list[re_id].id == 0)
    {
		pool_time_handle[re_id] = xTimerCreate("PoolTimer",pdMS_TO_TICKS(time_ms),pdFALSE,temp_id,pool_task_tim_callback);
		xTimerStart(pool_time_handle[re_id],0);			
		interval_msg_list[re_id].id = re_id;
	}
    else
    {
		if(time_ms <= 1000)
			return NULL;
		/*改变周期*/
		xTimerChangePeriod( pool_time_handle[re_id],  pdMS_TO_TICKS(time_ms) , 0 );
      	xTimerStart( pool_time_handle[re_id],0);
	}
		

#endif
	}
  	return NULL;
}

/** @brief add_task_into_pool
  * @note  time_ms  延时执行 task_fun 函数
  * @param
  * @retval
  */
void add_task_into_pool(void* (*task_fun)(void* arg,uint32_t time_ms), void* arg,uint32_t time_ms)
{
	pool_add_task(task_fun,arg,time_ms);
	
	if(gw_thread_pool->cur_queue_size > THREAD_POOL_MAX)
		return ;
	
  	osSemaphoreRelease(gw_thread_pool->xSem[gw_thread_pool->cur_queue_size-1]);
}

/*ID 可以与IO口对应 ，实际为定时器的ID*/
/* 0-15  bit io num    ID 累加？单次定时任务执行后系统自动释放资源？ 后续测试下 heap 资源空间
 * 16-31 bit io state  
 * 同一IO口延时指令避免重入
 */
void add_TimerTask_into_pool(uint32_t id,uint8_t *buf_temp,uint32_t time_ms)
{
	memset(interval_msg_list[id].buf,0,sizeof(interval_msg_list[id].buf));
	memcpy(interval_msg_list[id].buf,buf_temp,sizeof(interval_msg_list[id].buf));
			
	add_task_into_pool(timer_create_task,(void *)id,time_ms);	
}



