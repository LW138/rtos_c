/**
* @file    sched.c
 * @brief   implementation of the RTOS scheduler
 * @ingroup Scheduler
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
 * 1. Sched_init: initialize -> then scheduler tick
 * 2. Set up timer -> every 1 second
 * 3. ISR is triggered by timer
 * 4. ISR calls scheduler_tick
 * 5. scheduler_tick calls scheduler_select_next_task to select the next task -> next_task is updated
 * 6. context_switch() is called
*/

#include "scheduling/sched.h"
#include "tasks/task.h"
#include "scheduling/dispatcher.h"
#include "tasks/task_manager.h"
#include "SEGGER_SYSVIEW.h"

bool       is_context_switching = false;  /**< flag, if scheduler active*/
TCB_sctTCB_t*     current_task;                  /**< pointer to current task */
TCB_sctTCB_t*     next_task;                     /**< pointer to next selected task */
int8_t     current_task_index = -1;       /**< index of current task */

/**
 * @brief  return pointer to the current task control block (TCB) that is selected to be executed.
 */
TCB_sctTCB_t* get_current_task(void) {
    return current_task;
}

void init_sched(void) {
    //trigger sched init mark
    SCHED_MARK(SCHED_INIT);
    SCHED_LOGF("Scheduler initialized successfully!");

    //enable contex switching and trigger first scheduler run
    is_context_switching = true;
    scheduler_tick();
}


void scheduler_tick(void) {
    /* check if the scheduler is already initialized because systick interrupt could also be called before init_sched
     * if so -> early return */

    if (!is_context_switching) {
        return;
    }

    SEGGER_SYSVIEW_OnTaskStopExec();
    SCHED_MARK(SCHED_TICK);

    scheduler_select_next_task();
    context_switch();
}


void scheduler_select_next_task(void) {
    if (!is_context_switching){
        SCHED_LOGF("Scheduler not initialized!");
        return;
    }

    SCHED_MARK(SCHED_TASK_SELECTION);

    // Remember current task to log if task has changed later
    TCB_sctTCB_t* old_next_task = next_task;

    uint8_t highest_priority = UINT8_MAX;

    /* find task with the highest priority among all tasks in ready or running state*/
    for (int i = 0; i < NUMBER_OF_TASKS; i++) {
        if (task_list[i].eTaskState == TaskState_Ready || task_list[i].eTaskState == TaskState_Running) {
            if (task_list[i].u8TaskPrio < highest_priority) {
                highest_priority = task_list[i].u8TaskPrio;
                SCHED_LOGF("Highest priority: %u (Task %u)", highest_priority, task_list[i].u8TaskId);
            }
        }
    }


    /* do round-robin within all task with the highest priority, use an index to avoid starvation of equal prioritized tasks */
    bool found = false;
    for (int i = 1; i <= NUMBER_OF_TASKS; i++) {
        int idx = (current_task_index + i) % NUMBER_OF_TASKS;
        if ((task_list[idx].eTaskState == TaskState_Ready ||
             task_list[idx].eTaskState == TaskState_Running) &&
            task_list[idx].u8TaskPrio == highest_priority) {
            next_task = &task_list[idx];
            current_task_index = idx;
            found = true;
            SCHED_LOGF("Scheduler selected task %u with priority %u!", next_task->u8TaskId, next_task->u8TaskPrio);
            break;
        }
    }

    // If no task could be scheduler, set the next task to the idle task
    if (!found) {
        next_task = &idle_task;
        SCHED_LOGF("No user task available, switch to idle task!");
        SEGGER_SYSVIEW_OnIdle();
    }

    // Log if the next task is different from the old one
    if (old_next_task != next_task) {
        SCHED_LOGF("Task switch: from %u to %u, start dispatching", old_next_task ? old_next_task->u8TaskId : 0, next_task->u8TaskId);
    } else {
        SCHED_LOGF("Same task remains: %u", next_task->u8TaskId);
    }
}