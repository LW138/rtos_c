/**
 * @file    scheduling.h
 * @brief   scheduler of the RTOS
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-02
 *
 * This module implements the scheduler of the RTOS, which is responsible for
 * priority based, preemptive task scheduling and context switching.
 * Scheduling Algorithm is based on a priority-based round-robin approach.
 */

/** @defgroup Scheduler Scheduling
 *  @brief    Task-Selection and Context Switch
 *  @{
 */

#ifndef RTOS_SCHED_H
#define RTOS_SCHED_H

#include "tasks/task.h"
#include "config/conf.h"

#define SCHED_INIT             0  /**< Marker: Scheduler-Initalization */
#define SCHED_TICK             1  /**< Marker: Scheduler-Tick */
#define SCHED_TASK_SELECTION   2  /**< Marker: Task-Selection */
#define SCHED_CONTEXT_SWITCH   3  /**< Marker: Context Switch */


#if ENABLE_LOGGING_IN_SCHEDULING
#define SCHED_LOGF(fmt, ...) SEGGER_SYSVIEW_PrintfHost("[SCHED] " fmt, ##__VA_ARGS__)
#else
#define SCHED_LOGF(fmt, ...) do {} while (0)
#endif

#if ENABLE_LOGGING_IN_SCHEDULING
#define SCHED_MARK(ID) SEGGER_SYSVIEW_Mark(SCHED_TICK);
#else
#define SCHED_MARK(ID) do {} while (0)
#endif

extern TCB_t*   current_task;        /**< Pointer to the current task*/
extern int8_t   current_task_index;  /**< Index of current task in task list */
extern TCB_t*   next_task;           /**< pointer to the next task */

/**
 * @brief   initialize the scheduler.
 */
void init_sched(void);

/**
 * @brief   used to trigger the scheduler tick to select the next task.
 * @note    calls `scheduler_select_next_task()` to select the next task and trigger a context switch.
 */
void scheduler_tick(void);

/**
 * @brief   selects the next task to run based on the priority of the tasks and round robin approach.
 */
void scheduler_select_next_task(void);

/**
 * @brief   return pointer to the current task control block (TCB) that is selected to be executed.
 * @return  pointer to the current task control block (TCB)
 */
TCB_t* get_current_task(void);

#endif // RTOS_SCHED_H

/** @} */ /* End of Scheduling Group */
