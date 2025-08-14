/**
 * @file    tcb.h
 * @brief   Task Control Block (TCB) definition for RTOS
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-02
 *
 * This module defines the Task Control Block structure and
 * related types used to represent and manage tasks within the RTOS.
 */

/** @defgroup TCB Task Control Block
 *  @brief    Data structures for task management
 *  @{
 */

#ifndef RTOS_TCB_H
#define RTOS_TCB_H

#include <stdint.h>

/**
 * @brief   Stack size allocated to each task (in 32-bit words)
 */
#define TCB_TASK_STACK_SIZE (256u)

/**
 * @brief   Task state enumeration
 */
typedef enum {
    TASK_CREATED,
    TASK_READY,       /**< Task is ready to run */
    TASK_RUNNING,     /**< Task is currently running */
    TASK_BLOCKED,     /**< Task is blocked, waiting for event */
    TASK_DELETED,
} TCB_TaskState_t;

/**
 * @brief   Task Control Block structure
 *
 * Contains all context and metadata required to manage
 * a task within the RTOS scheduler and dispatcher.
 */
typedef struct {
    uint8_t           task_id;      /**< Unique task identifier */
    uint8_t           priority;     /**< Task priority (lower value = higher priority) */
    uint32_t*         task_sp;      /**< Current stack pointer */
    TCB_TaskState_t   state;        /**< Current execution state */
    uint32_t          time_slice;   /**< Remaining time slice for round-robin */
    uint32_t          stack[TCB_TASK_STACK_SIZE]; /**< Task stack area */
} TCB_t;

#endif // RTOS_TCB_H

/** @} */ /* end of TCB group */
