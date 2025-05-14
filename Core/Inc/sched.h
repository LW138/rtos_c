//
// Created by luca on 28.04.25.
//


#ifndef RTOS_SCHED_H
#define RTOS_SCHED_H

#include "task.h"

extern TCB_t* current_task;
extern TCB_t* next_task;
extern TCB_t* idle_task;

void sched_init(void);
void sched_start(void);
void scheduler_block(TCB_t* task);
void scheduler_unblock(TCB_t* task);
TCB_t* scheduler_select_next_task(void);
void scheduler_tick(void);


#endif //RTOS_SCHED_H
