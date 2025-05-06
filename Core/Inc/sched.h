//
// Created by luca on 28.04.25.
//


#ifndef RTOS_SCHED_H
#define RTOS_SCHED_H

#include "task.h"

#define MAX_NUMBER_OF_TASKS 10
static TCB_t task_list[MAX_NUMBER_OF_TASKS];
static uint8_t current_task_index = 0;

void sched_init(void);
void sched_start(void);
void sched_add_task(TCB_t task);
void sched_remove_task(uint8_t task_id);
void scheduler_block(TCB_t* task);
void scheduler_unblock(TCB_t* task);
TCB_t* scheduler_select_next_task(void);
void scheduler_tick(void);


#endif //RTOS_SCHED_H
