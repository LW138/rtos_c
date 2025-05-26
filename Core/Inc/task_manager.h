//
// Created by niki0 on 06.05.2025.
//

#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include "task.h"

#define NUMBER_OF_TASKS 3

extern TCB_t idle_task; // the idle task is a special task that is always running when no other task is ready
extern TCB_t task_list[NUMBER_OF_TASKS];

void init_tasks();
void sort_tasks_by_priority(void);

#endif //TASK_MANAGER_H
