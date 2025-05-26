//
// Created by luca on 05.05.25.
//
#include "sched.h"
#include "task.h"
#include "dispatcher.h"
#include "task_manager.h"


/*
 * 1. Sched_init: init -> dann scheduler tick
 * 2. Timer aufsetzen -> alle 1sek
 * 3. ISR wird durch Timer ausgelöst
 * 4. ISR ruft scheduler_tick auf
 * 5. scheduler_tick ruft scheduler_select_next_task auf um den nächsten Task auszuwählen -> next_task wird neugesetzt
 * 6. context_switch() wird aufgerufen
 *
 */


TCB_t* current_task;
TCB_t* next_task;
bool is_context_switching = false;
int8_t current_task_index = -1; // index of the currently running task in the task list

//TCB_t ready_list[3];
// all tasks that are ready to run

void init_sched(void) {
    // Initialize the scheduler
    is_context_switching = true;

    // Initialize the ready list with tasks from the task list
    //for (uint8_t i = 0; i < current_task_count; i++) {
    //    ready_list[i] = task_list[i];
  //  }


    // Start the scheduler
    scheduler_tick();
}

void scheduler_tick(void) {
    // check if the scheduler is already intialized because systick interrupt could be called before init_sched
    if (is_context_switching == false){
        return;
    }

    scheduler_select_next_task();

    context_switch();
}

void scheduler_select_next_task(void) {
    // search for the highest priority in the task list of the task manager
    uint8_t highest_priority = 99;

    for (int i = 0; i < NUMBER_OF_TASKS; i++) {
        if (task_list[i].state == TASK_READY) {
            if (task_list[i].priority < highest_priority) {
                highest_priority = task_list[i].priority;
            }
        }
    }

    // 2. do Round-Robin within the highest priority tasks starting with the current task index to avoid starvation
    for (int i = 1; i <= NUMBER_OF_TASKS; i++) {
        int idx = (current_task_index + i) % NUMBER_OF_TASKS;
        if (task_list[idx].state == TASK_READY &&
            task_list[idx].priority == highest_priority) {
            next_task = &task_list[idx];
            current_task_index = idx;
            return;
        }
    }

    // 3. if no task is in ready state, set the next task to the idle task
    next_task = &idle_task;


}


