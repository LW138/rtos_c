//
// Created by luca on 05.05.25.
//
#include "sched.h"
#include "task.h"
#include "dispatcher.h"
#include "task_manager.h"
#include "SEGGER_SYSVIEW.h"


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


TCB_t* get_current_task(void) {
    return current_task;
}

void init_sched(void) {
    // prepare scheduler for system view
    SEGGER_SYSVIEW_NameMarker(SCHED_INIT, "Init Scheduler");
    SEGGER_SYSVIEW_NameMarker(SCHED_TICK, "Scheduler Tick");
    SEGGER_SYSVIEW_NameMarker(SCHED_TASK_SELECTION, "Task Selection");
    SEGGER_SYSVIEW_NameMarker(SCHED_CONTEXT_SWITCH, "Context Switch");
    SEGGER_SYSVIEW_NameMarker(SCHED_STOP, "Scheduler Stop");

    SEGGER_SYSVIEW_Mark(SCHED_INIT);

    // init the scheduler to start working
    is_context_switching = true;

    // log the scheduler initialization
    SEGGER_SYSVIEW_PrintfHost("Scheduler initialized");
    // Start the scheduler
    scheduler_tick();
}

void scheduler_tick(void) {
    if(!first_switch){
        SEGGER_SYSVIEW_OnTaskStopExec();
    }

    SEGGER_SYSVIEW_Mark(SCHED_TICK);

    //SEGGER_SYSVIEW_PrintfHost("Scheduler tick");

    // check if the scheduler is already intialized because systick interrupt could be called before init_sched
    if (is_context_switching == false){
        return;
    }

    scheduler_select_next_task();
    context_switch();
}


void scheduler_select_next_task(void) {
    SEGGER_SYSVIEW_Mark(SCHED_TASK_SELECTION);

    // Remember current task for debugging
    TCB_t* old_next_task = next_task;

    // Search for the highest priority in the task list of the task manager
    uint8_t highest_priority = 99;
    uint8_t ready_tasks = 0;

    for (int i = 0; i < NUMBER_OF_TASKS; i++) {
        if (task_list[i].state == TASK_READY || task_list[i].state == TASK_RUNNING) {
            ready_tasks++;
            if (task_list[i].priority < highest_priority) {
                highest_priority = task_list[i].priority;
                SEGGER_SYSVIEW_PrintfHost("Highest priority: %u (Task ID: %u)",
                                          (unsigned int)highest_priority,
                                          (unsigned int)task_list[i].task_id);
            }
        }
    }

    SEGGER_SYSVIEW_PrintfHost("%u tasks are ready or running", (unsigned int)ready_tasks);

    // Do Round-Robin within the highest priority tasks starting with the current task index to avoid starvation
    bool task_found = false;
    for (int i = 1; i <= NUMBER_OF_TASKS; i++) {
        int idx = (current_task_index + i) % NUMBER_OF_TASKS;
        if ((task_list[idx].state == TASK_READY || task_list[idx].state == TASK_RUNNING) &&
            task_list[idx].priority == highest_priority) {
            next_task = &task_list[idx];
            current_task_index = idx;
            task_found = true;
            SEGGER_SYSVIEW_PrintfHost("Selected Task %u (Priority: %u)",
                                      (unsigned int)next_task->task_id,
                                      (unsigned int)next_task->priority);
            break; // Exit the loop once we found a task
        }
    }

    // If no task is in ready or running state, set the next task to the idle task
    if (!task_found) {
        next_task = &idle_task;
        SEGGER_SYSVIEW_PrintfHost("No suitable task found, switching to idle task");
        SEGGER_SYSVIEW_OnIdle();
    }

    // Check if a new task was selected
    if (old_next_task != next_task) {
        SEGGER_SYSVIEW_PrintfHost("Task switch: from Task %u to Task %u",
                                  old_next_task ? (unsigned int)old_next_task->task_id : 0,
                                  (unsigned int)next_task->task_id);
    } else {
        SEGGER_SYSVIEW_PrintfHost("Same task remains active: %u",
                                  (unsigned int)next_task->task_id);
    }
}
