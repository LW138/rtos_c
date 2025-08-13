//
// Created by luca on 05.05.25.
//

// system includes
#include <stdint.h>
#include <string.h>
#include <malloc.h>
#include <stdio.h>

// local includes
#include "tasks/task.h"
#include "scheduling/sched.h"
#include "SEGGER_SYSVIEW.h"


void task_create(TCB_t* task, void (*task_func)(void*), uint8_t task_id, uint8_t priority, uint32_t time_slice, void* args) {
    // create a new task control block
    //TCB_t* task = (TCB_t*)malloc(sizeof(TCB_t));
    memset(task, 0, sizeof(TCB_t)); // initialize the task control block to zero

    // set fixed values for task_id and priority as well as the task function and initial state
    task->task_id = task_id;
    task->priority = priority;
    task->time_slice = time_slice;
    task->state = TASK_CREATED;

    // Initialize the stack of the task
    init_stack(task, task_func, NULL);

    // log the creation of the task to SEGGER SystemView
    char task_name[20];
    if (task_id == 0){
        snprintf(task_name, sizeof(task_name), "Idle", task->task_id);
    }else{
        snprintf(task_name, sizeof(task_name), "Task %d", task->task_id);
    }


    SEGGER_SYSVIEW_OnTaskCreate(task_id);
    SEGGER_SYSVIEW_TASKINFO Info = {
            .TaskID     = task_id,
            .sName      = task_name,
            .Prio       = task->priority,
            .StackBase  = (U32)task->task_sp,   // or wherever your stack starts
    };
    SEGGER_SYSVIEW_SendTaskInfo(&Info);
}


void init_stack(TCB_t* task, void (*task_func)(void*), void* args){
    // set the stack pointer to the end of the array because the stack grows downwards
    uint32_t* sp = &task->stack[TCB_TASK_STACK_SIZE - 1];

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

    task->task_sp = sp;
}

void change_task_state(TCB_t* task, TCB_TaskState_t new_state, int block_reason) {
    if (task == NULL) {
        SEGGER_SYSVIEW_PrintfHost("Error: Task pointer is NULL\r\n");
        return;
    }

    // Notify SystemView of state transitions
    switch (new_state) {
        case TASK_BLOCKED:
            // Notify SystemView that the task is now blocked
            SEGGER_SYSVIEW_OnTaskStopReady(task->task_id, block_reason);
            scheduler_tick();
            break;
        case TASK_READY:
            // Task wird ready, SystemView benachrichtigen
            SEGGER_SYSVIEW_OnTaskStartReady(task->task_id);
            break;
        case TASK_DELETED:
            // Notify SystemView that the task is being deleted
            SEGGER_SYSVIEW_OnTaskTerminate(task->task_id);
            break;

        default:
            break;
    }

    // Interner Status wird zuletzt aktualisiert
    task->state = new_state;
}
