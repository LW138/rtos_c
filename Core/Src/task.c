//
// Created by luca on 05.05.25.
//

// system includes
#include <stdint.h>
#include <string.h>

// local includes
#include "task.h"

TCB_t task_create(void (*func)(void*), uint8_t task_id, uint8_t priority, void* args) {
    // create a new task control block
    TCB_t task;

    // set fixed values for task_id and priority
    task.task_id = task_id;
    task.priority = priority;

    // Set task state to ready as this marks the task as ready to run
    task.state = TASK_READY;

    // Initialize the task stack
    memset(task.stack, 0, sizeof(task.stack));

    // Set the initial stack pointer to the top of the stack
    task.task_sp = (uint32_t)&task.stack[TCB_TASK_STACK_SIZE - 1];

    // Set the function pointer
    task.task_function = func;

    task_list[current_task_index] = task; // add the task to the task list
    current_task_index ++; // increment the task index

    return task;
}

void change_task_state(TCB_t* task, TCB_TaskState_t state) {
    // Change the state of the task
    task->state = state;
}
