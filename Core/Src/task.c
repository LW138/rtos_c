//
// Created by luca on 05.05.25.
//

// system includes
#include <stdint.h>
#include <string.h>

// local includes
#include "task.h"

TCB_t task_create(void (*task_func)(void*), uint8_t task_id, uint8_t priority, void* args) {
    // create a new task control block
    TCB_t task;

    // set fixed values for task_id and priority
    task.task_id = task_id;
    task.priority = priority;

    // Set task state to ready as this marks the task as ready to run
    task.state = TASK_READY;

    // Set the task function pointer to the provided function
    task.task_func = task_func;

    // Initialize the stack of the task
    memset(task.stack, 0, sizeof(task.stack));

    // Set the initial stack pointer to the top of the stack
    task.task_sp = (uint32_t)&task.stack[TCB_TASK_STACK_SIZE - 1];

    // Set the function pointer
    task_list[current_task_index] = task; // add the task to the task list
    current_task_index ++; // increment the task index

    return task;
}

void change_task_state(TCB_t* task, TCB_TaskState_t state) {
    // Change the state of the task
    task->state = state;
}

void init_stack(TCB_t* task, void (*task_func)(void*), void* args){
    uint32_t* stack_top = task->stack + TCB_TASK_STACK_SIZE;

    // Inital Values for xPSR, PC, LR, R12, R3, R2, R1, R0
    *(--stack_top) = 0x01000000;               // xPSR
    *(--stack_top) = (uint32_t)task_func;      // PC
    *(--stack_top) = 0xFFFFFFFD;               // LR (return to thread using MSP)
    *(--stack_top) = 0x12121212;               // R12
    *(--stack_top) = 0x03030303;               // R3
    *(--stack_top) = 0x02020202;               // R2
    *(--stack_top) = 0x01010101;               // R1
    *(--stack_top) = (uint32_t)args;            // R0

    // Inital values for R4-R11
    *(--stack_top) = 0x11111111;               // R11
    *(--stack_top) = 0x10101010;               // R10
    *(--stack_top) = 0x09090909;               // R9
    *(--stack_top) = 0x08080808;               // R8
    *(--stack_top) = 0x07070707;               // R7
    *(--stack_top) = 0x06060606;               // R6
    *(--stack_top) = 0x05050505;               // R5
    *(--stack_top) = 0x04040404;               // R4

    task->task_sp = (uint32_t)stack_top;
}

