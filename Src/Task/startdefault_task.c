#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "startdefault_task.h"
#include "thread_pool.h"
#include "hal_log.h"
#include "watchdog_task.h"
#include "led_task.h"
#include "uartdebug_task.h"
#include "rs422_recv_task.h"
#include "can_task.h"
#include "rf_recv_task.h"
#include "rf_connect_task.h"

extern osThreadId defaultTaskHandle;

osThreadId watchdogTaskHandle;
osThreadId ledTaskHandle;
osThreadId uartdebugTaskHandle;
osThreadId rs422ArecvTaskHandle;
osThreadId rs422BrecvTaskHandle;
osThreadId rs422CrecvTaskHandle;
osThreadId rs422DrecvTaskHandle;
osThreadId canTaskHandle;
osThreadId rfRecvTaskHandle;
osThreadId rfConnectTaskHandle;

void StartDefaultTask(void const * argument)
{ 
    LOG(INFO,"\r\n heapcheck : %d\r\n",xPortGetFreeHeapSize());
    taskENTER_CRITICAL();	/*进入临界区*/

    // MX_LWIP_Init();
    osThreadDef(watchdogTask, watchdog_task, osPriorityNormal, 0, 128);
    watchdogTaskHandle = osThreadCreate(osThread(watchdogTask), NULL);

    osThreadDef(ledTask, led_task, osPriorityNormal, 0, 128);
    ledTaskHandle = osThreadCreate(osThread(ledTask), NULL);

    osThreadDef(debugTask, uart_debug_task, osPriorityNormal, 0, 256);
    uartdebugTaskHandle = osThreadCreate(osThread(debugTask), NULL);

    osThreadDef(Rs422ArecvTask, rs422_1_recv_task, osPriorityNormal, 0, 256);
    rs422ArecvTaskHandle = osThreadCreate(osThread(Rs422ArecvTask), NULL);
    
    osThreadDef(Rs422BrecvTask, rs422_2_recv_task, osPriorityNormal, 0, 256);
    rs422BrecvTaskHandle = osThreadCreate(osThread(Rs422BrecvTask), NULL);

    osThreadDef(Rs422CrecvTask, rs422_3_recv_task, osPriorityNormal, 0, 256);
    rs422CrecvTaskHandle = osThreadCreate(osThread(Rs422CrecvTask), NULL);

    osThreadDef(Rs422DrecvTask, rs422_4_recv_task, osPriorityNormal, 0, 256);
    rs422DrecvTaskHandle = osThreadCreate(osThread(Rs422DrecvTask), NULL);
    
    osThreadDef(CanrecvTask, can_recv_task, osPriorityNormal, 0, 256);
    canTaskHandle = osThreadCreate(osThread(CanrecvTask), NULL);

    osThreadDef(rfrecvTask, rf_recv_task, osPriorityNormal, 0, 256);
    rfRecvTaskHandle = osThreadCreate(osThread(rfrecvTask), NULL);

    osThreadDef(rfconnTask, rf_connect_task, osPriorityNormal, 0, 256);
    rfConnectTaskHandle = osThreadCreate(osThread(rfconnTask), NULL);

    /*线程池*/
    thread_pool_init();

    LOG(INFO,"\r\n heapcheck : %d\r\n",xPortGetFreeHeapSize());
    taskEXIT_CRITICAL();	/*退出临界区*/
    vTaskDelete(defaultTaskHandle);
}
