//
// Created by luca on 28.04.25.
//


#ifndef RTOS_SCHED_H
#define RTOS_SCHED_H

#include "task.h"

#define SCHED_INIT   0
#define SCHED_TICK   1
#define SCHED_TASK_SELECTION  2
#define SCHED_CONTEXT_SWITCH 3
#define SCHED_STOP 4

extern TCB_t* current_task;
extern int8_t current_task_index;
extern TCB_t* next_task;
extern TCB_t ready_list[3]; // all tasks that are ready to run

void init_sched(void);
void scheduler_select_next_task(void);
void scheduler_tick(void);

TCB_t* get_current_task(void);

#endif //RTOS_SCHED_H