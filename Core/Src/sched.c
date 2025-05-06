//
// Created by luca on 05.05.25.
//
#include "sched.h"

void sched_init(void) {
    // Initialize the scheduler
    // This function can be used to initialize any data structures or variables needed for the scheduler
}

void sched_start(void) {
    // Start the scheduler
    // This function can be used to start the scheduler and begin task execution
}


void scheduler_tick(void) {
    // This function is called on each tick interrupt
    // It can be used to manage task time slices and perform context switching
}

void sched_add_task(TCB_t task) {
    if (current_task_index < MAX_NUMBER_OF_TASKS) {
        task_list[current_task_index] = task;
        current_task_index++;
    }
}


void sched_remove_task(uint8_t task_id) {
    // iterate through all scheduler tasks
    for (uint8_t i = 0; i < current_task_index; i++) {
        // check if the task id matches
        if (task_list[i].task_id == task_id) {
            // shift all following tasks to remove the task
            for (uint8_t j = i; j < current_task_index - 1; j++) {
                task_list[j] = task_list[j + 1];
            }
            current_task_index--;
            break;
        }
    }
}


