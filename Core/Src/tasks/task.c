/**
* @file    task.c
 * @brief   Task management functions for RTOS
 * @ingroup Task
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

// system includes
#include <string.h>
#include <malloc.h>
#include <stdio.h>

// local includes
#include "tasks/task.h"
#include "tasks/task_manager.h"
#include "scheduling/sched.h"
#include "SEGGER_SYSVIEW.h"


void task_create(TCB_sctTCB_t* task, void (*task_func)(void*), uint8_t task_id, uint8_t priority, char* task_name, void* args) {
    // create a new task control block
    //TCB_sctTCB_t* task = (TCB_sctTCB_t*)malloc(sizeof(TCB_sctTCB_t));
    memset(task, 0, sizeof(TCB_sctTCB_t)); // initialize the task control block to zero

    // set fixed values for u8TaskId and priority as well as the task function and initial state
    task->u8TaskId = task_id;
    task->u8TaskPrio = priority;
    task->eTaskState = TaskState_Created;

    // Initialize the stack of the task
    init_stack(task, task_func, NULL);

    // log the creation of the task to SEGGER SystemView
    if (task_id != IDLE_TASK_ID){
        char task_name_with_id[64];
        snprintf(task_name_with_id, sizeof(task_name_with_id), "%s (ID: %d)", task_name, task_id);
        SEGGER_SYSVIEW_OnTaskCreate(task_id);
        SEGGER_SYSVIEW_TASKINFO Info = {
                .TaskID     = task_id,
                .sName      = task_name_with_id,
                .Prio       = task->u8TaskPrio,
                .StackBase  = task->u32TaskSP,   // or wherever your stack starts
        };
        SEGGER_SYSVIEW_SendTaskInfo(&Info);
    }

}


void init_stack(TCB_sctTCB_t* task, void (*task_func)(void*), void* args){
    // set the stack pointer to the end of the array because the stack grows downwards
    uint32_t* sp = &task->au32TaskStack[TCB_TASK_STACK_SIZE - 1];

    // create an initial stack frame for the first context switch
    *(--sp) = 0x01000000;               // PSR reset value
    *(--sp) = (uint32_t)task_func;      // PC start of task function
    *(--sp) = 0xFFFFFFFD;               // LR rest value
    *(--sp) = 0x12121212;               // R12 dummy value
    *(--sp) = 0x03030303;               // R3 dummy value
    *(--sp) = 0x02020202;               // R2 dummy value
    *(--sp) = 0x01010101;               // R1 dummy value
    *(--sp) = (uint32_t)args;

    // Inital values for R4-R11 with dummy data
    *(--sp) = 0x11111111;
    *(--sp) = 0x10101010;
    *(--sp) = 0x09090909;
    *(--sp) = 0x08080808;
    *(--sp) = 0x07070707;
    *(--sp) = 0x06060606;
    *(--sp) = 0x05050505;
    *(--sp) = 0x04040404;

    task->u32TaskSP = (uint32_t) sp;
}

void change_task_state(TCB_sctTCB_t* task, TCB_eTastStates_t new_state, int block_reason) {
    if (task == NULL) {
        SEGGER_SYSVIEW_PrintfHost("Error: Task pointer is NULL\r\n");
        return;
    }
    // Interner Status wird zuletzt aktualisiert
    task->eTaskState = new_state;

    // Notify SystemView of state transitions
    switch (new_state) {
        case TaskState_Blocked:
            // Notify SystemView that the task is now blocked
            SEGGER_SYSVIEW_OnTaskStopReady(task->u8TaskId, block_reason);
            scheduler_tick();
            break;
        case TaskState_Ready:
            // Task wird ready, SystemView benachrichtigen
            SEGGER_SYSVIEW_OnTaskStartReady(task->u8TaskId);
            break;
        case TaskState_Deleted:
            // Notify SystemView that the task is being deleted
            SEGGER_SYSVIEW_OnTaskTerminate(task->u8TaskId);
            break;
        default:
            break;
    }


}

int task_set_priority(TCB_sctTCB_t* task, uint8_t new_priority) {
    if (task == NULL) {
        SEGGER_SYSVIEW_PrintfHost("Error: Cannot set priority - task pointer is NULL\r\n");
        return -1;
    }

    uint8_t old_priority = task->u8TaskPrio;
    
    // Update the task priority
    task->u8TaskPrio = new_priority;
    
    // Log the priority change to SystemView
    SEGGER_SYSVIEW_PrintfHost("Task %u priority changed from %u to %u\r\n", 
                             task->u8TaskId, old_priority, new_priority);
    
    // If the task is ready or running, trigger scheduler to re-evaluate
    if (task->eTaskState == TaskState_Ready || task->eTaskState == TaskState_Running) {
        scheduler_tick();
    }
    
    return 0;
}
