/**
 * @file    mutex.h
 * @brief   Mutex module of the RTOS
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-05-26
 *
 * This module implements mutual exclusion locks (mutexes) for the RTOS,
 * including creation, locking (blocking and non-blocking), unlocking,
 * and deletion, with support for priority inheritance.
 */

/** @defgroup Mutex Mutex
 *  @brief    Mutual Exclusion Locks
 *  @{ */

#ifndef RTOS_MUTEX_H
#define RTOS_MUTEX_H


#include "tasks/tcb.h"
#include <stdint.h>
#include "config/conf.h"

#if ENABLE_LOGGING_IN_MUTEX
#define MUTEX_LOGF(fmt, ...) SEGGER_SYSVIEW_PrintfHost("[MUT] " fmt, ##__VA_ARGS__)
#else
#define MUTEX_LOGF(fmt, ...) do {} while (0)
#endif

#if ENABLE_LOGGING_IN_MUTEX
#define MUTEX_MARK(ID) SEGGER_SYSVIEW_Mark(ID);
#else
#define MUTEX_MARK(ID) do {} while (0)
#endif

/** @brief Global counter for mutex IDs */
static uint8_t mutex_id_counter = 0;

/** @enum Mutex_AccessStatus_t
 *  @brief Status codes for mutex access operations.
 */
typedef enum{
    MUTEX_ACCESS_GRANTED, /**< Access granted, lock acquired */
    MUTEX_ACCESS_DENIED,  /**< Access denied, lock not acquired */
    MUTEX_UNLOCKED,       /**< Mutex is currently unlocked */
    MUTEX_WAITING,        /**< Task is waiting for the mutex */
    MUTEX_ERROR,          /**< Error during mutex operation */
} Mutex_AccessStatus_t;

/** @enum Mutex_Status_t
 *  @brief Possible states of a mutex.
 */
typedef enum{
    MUTEX_AVAILABLE, /**< Mutex is available for locking */
    MUTEX_LOCKED,    /**< Mutex is currently locked */
    MUTEX_DELETED    /**< Mutex has been deleted */
} Mutex_Status_t;

/**
 * @typedef Mutex_WaitingTask_t
 * @brief Structure representing a task waiting for a mutex.
 */
typedef struct Mutex_WaitingTask {
    TCB_sctTCB_t* task; /**< Pointer to the task that is waiting for the mutex */
    struct Mutex_WaitingTask* next; /**< Pointer to the next task in the waiting queue */
} Mutex_WaitingTask_t;

/**
 * @typedef Mutex_t
 * @brief Structure storing mutex information.
 *
 * @var Mutex_t::id Unique identifier for the mutex
 * @var Mutex_t::status Current status of the mutex
 * @var Mutex_t::owner Pointer to the task that owns the mutex
 * @var Mutex_t::waiting_task Head of the waiting task queue
 * @var Mutex_t::original_priority Original task priority for priority inheritance
 */
typedef struct{
    uint8_t id; /**< Unique identifier for the mutex */
    Mutex_Status_t status; /**< Current status of the mutex */
    TCB_sctTCB_t* owner; /**< Pointer to the task that owns the mutex */
    Mutex_WaitingTask_t* waiting_task; /**< Pointer to the task that is waiting for the mutex */
    uint8_t original_priority; /**< Original priority of the mutex owner (for priority inheritance) */
} Mutex_t;

/**
 * @brief   Initializes a mutex.
 * @param[in,out] mutex Pointer to the mutex to initialize.
 */
void create_mutex(Mutex_t* mutex);

/**
 * @brief   Attempts to lock a mutex, blocking until available.
 * @param[in,out] mutex            Pointer to the mutex.
 * @param[in]     requesting_task  Pointer to the task requesting the lock.
 * @return  Mutex_AccessStatus_t    Result of the lock operation.
 */
Mutex_AccessStatus_t lock_mutex_blocking(Mutex_t* mutex, TCB_sctTCB_t* requesting_task);

/**
 * @brief   Unlocks a mutex, potentially waking a waiting task.
 * @param[in,out] mutex            Pointer to the mutex.
 * @param[in]     requesting_task  Pointer to the task releasing the lock.
 * @return  Mutex_AccessStatus_t    Result of the unlock operation.
 */
Mutex_AccessStatus_t unlock_mutex_blocking(Mutex_t* mutex, TCB_sctTCB_t* requesting_task);

/**
 * @brief   Attempts to lock a mutex without blocking.
 * @param[in,out] mutex            Pointer to the mutex.
 * @param[in]     requesting_task  Pointer to the task requesting the lock.
 * @return  Mutex_AccessStatus_t    Result of the lock operation.
 */
Mutex_AccessStatus_t lock_mutex_non_blocking(Mutex_t* mutex, TCB_sctTCB_t* requesting_task);

/**
 * @brief   Attempts to unlock a mutex without blocking.
 * @param[in,out] mutex            Pointer to the mutex.
 * @param[in]     requesting_task  Pointer to the task releasing the lock.
 * @return  Mutex_AccessStatus_t    Result of the unlock operation.
 */
Mutex_AccessStatus_t unlock_mutex_non_blocking(Mutex_t* mutex, TCB_sctTCB_t* requesting_task);

/**
 * @brief   Outputs information about the mutex state (for debugging).
 * @param[in] mutex               Pointer to the mutex.
 */
void info_mutex(Mutex_t* mutex);

/**
 * @brief   Deletes a mutex, resetting its state.
 * @param[in,out] mutex            Pointer to the mutex to delete.
 */
void delete_mutex(Mutex_t* mutex);

#endif // RTOS_MUTEX_H

/** @} */ /* End of Mutex Group */
