/**
 * @file    task.h
 * @brief   Task creation and management interface for RTOS
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-02
 *
 * Defines the API for creating tasks, initializing their stacks,
 * and managing task state transitions within the RTOS.
 */

/** @defgroup Task Task API
 *  @brief    Task lifecycle and state utilities
 *  @{
 */

#ifndef RTOS_TASK_H
#define RTOS_TASK_H

#include <stdint.h>
#include "tcb.h"


/**
 * @brief   Create and initialize a new task control block
 *
 * Configures the task's entry function, identifier, priority,
 * initial burst time, and argument pointer, and sets up its stack.
 *
 * @param[out] task        Pointer to the TCB to initialize
 * @param[in]  task_func   Entry function for the task
 * @param[in]  task_id     Unique task identifier
 * @param[in]  priority    Task priority (lower value = higher priority)
 * @param[in]  burst_time  Initial CPU time slice or workload estimate
 * @param[in]  args        Argument passed to the task function
 */
void task_create(TCB_sctTCB_t* task,
                 void (*task_func)(void*),
                 uint8_t task_id,
                 uint8_t priority,
                 char* task_name,
                 void* args);

/**
 * @brief   Initialize the stack for a new task
 *
 * Sets up the initial stack frame so that on the first context switch,
 * the task starts executing at task_func with args.
 *
 * @param[in,out] task        Pointer to the TCB whose stack to initialize
 * @param[in]     task_func   Entry function for the task
 * @param[in]     args        Argument passed to the task function
 */
void init_stack(TCB_sctTCB_t* task,
                void (*task_func)(void*),
                void* args);

/**
 * @brief   Change the execution state of a task
 *
 * Updates the task's state field to the new state.
 *
 * @param[in,out] task        Pointer to the TCB to update
 * @param[in]     new_state   New state to assign (TCB_eTastStates_t)
 */
void change_task_state(TCB_sctTCB_t* task, TCB_eTastStates_t new_state, int block_reason);

/**
 * @brief   Change the priority of a task at runtime
 *
 * Updates the task's priority field and triggers scheduler re-evaluation.
 * Lower values indicate higher priority.
 *
 * @param[in,out] task          Pointer to the TCB to update
 * @param[in]     new_priority  New priority value (0 = highest priority)
 * @return        0 on success, -1 on error
 */
int task_set_priority(TCB_sctTCB_t* task, uint8_t new_priority);

#endif // RTOS_TASK_H

/** @} */ /* end of Task */