/**
 * @file    task_manager.h
 * @brief   Task manager interface for RTOS
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-02
 *
 * This module provides initialization and management functions
 * for all RTOS tasks, including the idle task and the task list.
 */

/** @defgroup TaskManager Task Manager
 *  @brief    Task creation and management utilities
 *  @{
 */

#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include "tasks/task.h"

/**
 * @brief   Total number of user-defined tasks (excluding idle task)
 */
#define NUMBER_OF_TASKS 3

/**
 * @brief   The idle task used when no other task is ready.
 *
 * The idle task must always be in TaskState_Running state and
 * provides a safe loop when no other tasks are available.
 */
extern TCB_sctTCB_t idle_task;
#define IDLE_TASK_ID 0

/**
 * @brief   Array of all user tasks managed by the RTOS.
 *
 * The scheduler selects from this list based on task state and priority.
 */
extern TCB_sctTCB_t task_list[NUMBER_OF_TASKS];

/**
 * @brief   Initialize all tasks and configure their initial state.
 *
 * Sets up the idle task and user tasks, assigns task IDs,
 * priorities, entry functions, and initial stack pointers.
 */
void init_tasks(void);


/**
 * @brief   The idle task function that runs when no other tasks are ready.
 *
 * This function is a simple loop that does nothing but wait for
 * context switches, ensuring the CPU remains active.
 *
 * @param args  Pointer to any arguments (not used in idle task).
 */
void idle(void *args);

#endif // TASK_MANAGER_H

/** @} */ /* end of TaskManager group */
