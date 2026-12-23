/**
* @file    task_manager.c
 * @brief   Task manager implementation for RTOS
 * @ingroup TaskManager
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

#include "tasks/task_manager.h"
#include "tasks/task.h"
#include "SEGGER_SYSVIEW.h"
#include <stddef.h>
#include "stm32l4xx.h"

TCB_sctTCB_t task_list[NUMBER_OF_TASKS];
TCB_sctTCB_t idle_task;


void idle(void *args){
    (void)args;
    while (1) {
        __WFI();
    }
}


void init_tasks(void) {
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing tasks");
    task_create(&idle_task, idle, IDLE_TASK_ID, 15, "IDLE", NULL);
    SEGGER_SYSVIEW_PrintfHost("Idle task initialized");
}