//
// Created by niki0 on 06.05.2025.
//

#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include "task.h"

#define MAX_NUMBER_OF_TASKS 10
static TCB_t task_list[MAX_NUMBER_OF_TASKS];
static uint8_t current_task_index = 0;

void get_task_list(TCB_t* task_list_out);
void add_task(TCB_t task);
void remove_task(uint8_t task_id);

#endif //TASK_MANAGER_H
