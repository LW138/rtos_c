//
// Created by luca on 28.04.25.
//

#ifndef RTOS_SCHED_H
#define RTOS_SCHED_H


void sched_init(void);

void sched_start(void);

void sched_add_task(void (*task)(void), uint8_t priority);

void sched_remove_task(uint8_t task_id);

void scheduler_block(TaskControlBlock* task);

void scheduler_unblock(TaskControlBlock* task);

TaskControlBlock* scheduler_select_next_task();

void scheduler_tick();



#endif //RTOS_SCHED_H
