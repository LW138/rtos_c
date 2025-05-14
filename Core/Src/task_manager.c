//
// Created by niki0 on 06.05.2025.
//
# include "task_manager.h"



void get_task_list(TCB_t* task_list_out) {
    // copy the task list to the output parameter
    for (uint8_t i = 0; i < current_task_index; i++) {
        task_list_out[i] = task_list[i];
    }
}

void add_task(TCB_t task) {
    if (current_task_index < MAX_NUMBER_OF_TASKS) {
        task_list[current_task_index] = task;
        current_task_index++;
    }
}


void remove_task(uint8_t task_id) {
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