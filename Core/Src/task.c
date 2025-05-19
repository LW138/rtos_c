//
// Created by luca on 05.05.25.
//

// system includes
#include <stdint.h>
#include <string.h>
#include <malloc.h>

// local includes
#include "task.h"
#include "main.h"

TCB_t* current_task;
TCB_t* next_task;
TCB_t* idle_task;

void task_create(TCB_t* task, void (*task_func)(void*), uint8_t task_id, uint8_t priority, void* args) {
    // create a new task control block
    //TCB_t* task = (TCB_t*)malloc(sizeof(TCB_t));
    memset(task, 0, sizeof(TCB_t)); // initialize the task control block to zero

    // set fixed values for task_id and priority as well as the task function and initial state
    task->task_id = task_id;
    task->priority = priority;
    task->task_func = task_func;
    task->state = TASK_READY;

    // Initialize the stack of the task
    init_stack(task, task_func, NULL);
}

void change_task_state(TCB_t* task, TCB_TaskState_t state) {
    // Change the state of the task
    task->state = state;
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

void init_tasks(void) {

    //IDLE task init
    task_create(&task_list[0],idle, 0, 0, NULL);

    // create the first task
    task_create(&task_list[1], example_task, 1, 1, NULL);

    // create the second task
    task_create(&task_list[2], example_task2, 2, 2, NULL);


    idle_task = &task_list[1];
    current_task = &task_list[1];
    next_task = &task_list[2];
}




