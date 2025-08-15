/**
 * @file    semaphore.h
 * @brief   Binary semaphore module of the RTOS
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-05-26
 *
 * This module implements binary semaphores for the RTOS,
 * including creation, acquiring (blocking and non-blocking),
 * releasing, flushing the waiting queue, and deletion.
 */

/** @defgroup Semaphore Binary Semaphores
 *  @brief    Binary semaphore primitives
 *  @{ */

#ifndef BINARY_SEMAPHORE_H
#define BINARY_SEMAPHORE_H

#include <stdint.h>
#include "tasks/task.h"  /**< Für TCB_sctTCB_t */
#include "config/conf.h"

// Semaphore Logging Macros
#if ENABLE_LOGGING_IN_SEMAPHORE
    #include "SEGGER_SYSVIEW.h"
    #define SEMAPHORE_LOGF(fmt, ...) SEGGER_SYSVIEW_PrintfHost("[SEM]: " fmt, ##__VA_ARGS__)
#else
    #define SEMAPHORE_LOGF(fmt, ...)
#endif

/** @enum SemaphoreStatus_t
 *  @brief Current status of a semaphore.
 */
typedef enum {
    SEMAPHORE_AVAILABLE, /**< Semaphore is available */
    SEMAPHORE_TAKEN,     /**< Semaphore has been taken by a task */
    SEMAPHORE_DELETED    /**< Semaphore has been deleted */
} SemaphoreStatus_t;

/** @typedef Semaphore_WaitingTask_t
 *  @brief Node representing a task waiting for the semaphore.
 */
typedef struct Semaphore_WaitingTask_t {
    TCB_sctTCB_t* task;                         /**< Pointer to the waiting task */
    struct Semaphore_WaitingTask_t* next; /**< Next waiting task in queue */
} Semaphore_WaitingTask_t;

/** @typedef Semaphore_t
 *  @brief Structure storing semaphore information.
 *
 *  @var status Current status of the semaphore
 *  @var waiting_task Head of the waiting tasks queue
 */
typedef struct {
    SemaphoreStatus_t status;            /**< Current status of the semaphore */
    Semaphore_WaitingTask_t* waiting_task; /**< Head of the waiting queue */
} Semaphore_t;

/** @enum Semaphore_AccessStatus_t
 *  @brief Status codes for semaphore access operations.
 */
typedef enum {
    SEMAPHORE_ACCESS_GRANTED, /**< Access granted or operation succeeded */
    SEMAPHORE_WAITING,        /**< Task is queued waiting for access */
    SEMAPHORE_ERROR           /**< Error during semaphore operation */
} Semaphore_AccessStatus_t;

/**
 * @brief   Initializes a semaphore.
 * @param[in,out] sem Pointer to the semaphore to initialize.
 */
void create_semaphore(Semaphore_t* sem);

/**
 * @brief take a semaphore, setting its status to taken.
 * @param[in,out] sem Pointer to the semaphore.
 */
void take_semaphore(Semaphore_t* sem);

/**
 * @brief   Deletes a semaphore, resetting its state and freeing resources.
 * @param[in,out] sem Pointer to the semaphore to delete.
 */
void delete_semaphore(Semaphore_t* sem);

/**
 * @brief   Attempts to acquire a semaphore, blocking until available.
 * @param[in,out] sem Pointer to the semaphore.
 * @param[in]     requesting_task Pointer to the task requesting the semaphore.
 * @return  Semaphore_AccessStatus_t Result of the acquire operation.
 */
Semaphore_AccessStatus_t acquire_semaphore_blocking(Semaphore_t* sem, TCB_sctTCB_t* requesting_task);

/**
 * @brief   Attempts to acquire a semaphore without blocking.
 * @param[in,out] sem Pointer to the semaphore.
 * @param[in]     requesting_task Pointer to the task requesting the semaphore.
 * @return  Semaphore_AccessStatus_t Result of the acquire operation.
 */
Semaphore_AccessStatus_t acquire_semaphore_non_blocking(Semaphore_t* sem, TCB_sctTCB_t* requesting_task);

/**
 * @brief   Releases a semaphore, potentially waking a waiting task.
 * @param[in,out] sem Pointer to the semaphore to release.
 * @return  Semaphore_AccessStatus_t Result of the release operation.
 */
Semaphore_AccessStatus_t release_semaphore(Semaphore_t* sem);

/**
 * @brief   Flushes the semaphore waiting queue, waking all waiting tasks.
 * @param[in,out] sem Pointer to the semaphore to flush.
 */
void flush_semaphore(Semaphore_t* sem);

/**
 * @brief   Outputs information about the semaphore state (for debugging).
 * @param[in] sem Pointer to the semaphore.
 */
void info_semaphore(Semaphore_t* sem);

#endif // BINARY_SEMAPHORE_H

/** @} */ /* End of Semaphore Group */
