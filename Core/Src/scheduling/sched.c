/**
 * @file    scheduling.c
 * @brief   implementation of the RTOS scheduler
 * @ingroup Scheduler
 * @date    2025-08-02
 *
 *
 * 1. Sched_init: initialize -> then scheduler tick
 * 2. Set up timer -> every 1 second
 * 3. ISR is triggered by timer
 * 4. ISR calls scheduler_tick
 * 5. scheduler_tick calls scheduler_select_next_task to select the next task -> next_task is updated
 * 6. context_switch() is called
 *
 */

#include "scheduling/sched.h"
#include "tasks/task.h"
#include "scheduling/dispatcher.h"
#include "tasks/task_manager.h"
#include "SEGGER_SYSVIEW.h"

bool       is_context_switching = false;  /**< flag, if scheduler active*/
TCB_t*     current_task;                  /**< pointer to current task */
TCB_t*     next_task;                     /**< pointer to next selected task */
int8_t     current_task_index = -1;       /**< index of current task */

/**
 * @brief  return pointer to the current task control block (TCB) that is selected to be executed.
 */
TCB_t* get_current_task(void) {
    return current_task;
}

void init_sched(void) {
    // system view markers for the scheduler
    SEGGER_SYSVIEW_NameMarker(SCHED_INIT,           "Init Scheduler");
    SEGGER_SYSVIEW_NameMarker(SCHED_TICK,           "Scheduler Tick");
    SEGGER_SYSVIEW_NameMarker(SCHED_TASK_SELECTION, "Task Selection");
    SEGGER_SYSVIEW_NameMarker(SCHED_CONTEXT_SWITCH, "Context Switch");

    SEGGER_SYSVIEW_Mark(SCHED_INIT);
    SEGGER_SYSVIEW_PrintfHost("Scheduler initialized");

    is_context_switching = true;
    scheduler_tick();
}

void scheduler_tick(void) {
    SEGGER_SYSVIEW_OnTaskStopExec();
    SEGGER_SYSVIEW_Mark(SCHED_TICK);

    // check if the scheduler is already intialized because systick interrupt could be called before init_sched
    if (!is_context_switching) {
        return;
    }

    scheduler_select_next_task();
    context_switch();
}

void scheduler_select_next_task(void) {
    SEGGER_SYSVIEW_Mark(SCHED_TASK_SELECTION);

    // Remember current task for debugging
    TCB_t* old_next_task = next_task;


    uint8_t highest_priority = UINT8_MAX;
    uint8_t ready_count = 0;

    /* find task with the highest priority among all read or running tasks*/
    for (int i = 0; i < NUMBER_OF_TASKS; i++) {
        if (task_list[i].state == TASK_READY || task_list[i].state == TASK_RUNNING) {
            ready_count++;
            if (task_list[i].priority < highest_priority) {
                highest_priority = task_list[i].priority;
                SEGGER_SYSVIEW_PrintfHost(
                        "Highest priority: %u (Task %u)",
                        highest_priority,
                        task_list[i].task_id);
            }
        }
    }
    SEGGER_SYSVIEW_PrintfHost("%u tasks are ready or running",
                              ready_count);

    /* do round-robin within all task with same priority, use a index to avoid starvation of equal prioritized tasks */
    bool found = false;
    for (int i = 1; i <= NUMBER_OF_TASKS; i++) {
        int idx = (current_task_index + i) % NUMBER_OF_TASKS;
        if ((task_list[idx].state == TASK_READY ||
             task_list[idx].state == TASK_RUNNING) &&
            task_list[idx].priority == highest_priority) {
            next_task = &task_list[idx];
            current_task_index = idx;
            found = true;
            SEGGER_SYSVIEW_PrintfHost(
                    "Selected Task %u (Priority %u)",
                    next_task->task_id, next_task->priority);
            break;
        }
    }

    // If no task is in ready or running state, set the next task to the idle task
    if (!found) {
        next_task = &idle_task;
        SEGGER_SYSVIEW_PrintfHost("Switching to idle task");
        SEGGER_SYSVIEW_OnIdle();
    }

    // Log if the next task is different from the old one
    if (old_next_task != next_task) {
        SEGGER_SYSVIEW_PrintfHost(
                "Task switch: from %u to %u",
                old_next_task ? old_next_task->task_id : 0,
                next_task->task_id);
    } else {
        SEGGER_SYSVIEW_PrintfHost(
                "Same task remains: %u",
                next_task->task_id);
    }
}