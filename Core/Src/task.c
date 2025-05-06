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

    // Set the time slice to default
    task.time_slice = DEFAULT_TASK_TIME_SLICE_IN_SECONDS;

    // Set the function pointer
    task.task_function = func;

    return task;
}

TCB_t* get_task_tcb(uint8_t task_id) {
    // iterate through all scheduler tasks
    for (uint8_t i = 0; i < MAX_NUMBER_OF_TASKS; i++) {
        // check if the task id matches
        if (task_list[i].task_id == task_id) {
            return &task_list[i];
        }
    }
    // return null if no task was found
    TCB_t null_task;
    memset(&null_task, 0, sizeof(TCB_t));
    return &null_task;
}


void task_delete(uint8_t task_id) {
    TCB_t* task = get_task_tcb(task_id);
    if (task != NULL) {
        task->state = TASK_SUSPENDED;
    }
}

void set_time_slice(uint8_t task_id, uint8_t time_slice) {
    TCB_t* task = get_task_tcb(task_id);
    if (task != NULL) {
        task->time_slice = time_slice;
    }
}