/**
* @file    conf.h
 * @brief   Global RTOS configuration and logging switches.
 * @details Defines scheduling timing, trace markers, blocking reasons, and feature logging toggles used
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
 * This file contains configuration settings for the RTOS scheduler, trace markers for logging,
 */


#ifndef RTOS_CONF_H
#define RTOS_CONF_H

/**< Scheduler tick period in milliseconds (drives task selection/dispatch). */
#define SCHEDULING_TIME_INTERVAL_IN_MS 200

/* ---- Trace markers for SystemView/RTT logging (do not change values) ---- */
#define SCHED_INIT             0  /**< Marker: Scheduler initialization. */
#define SCHED_TICK             1  /**< Marker: Scheduler tick. */
#define SCHED_TASK_SELECTION   2  /**< Marker: Task selection. */
#define SCHED_CONTEXT_SWITCH   3  /**< Marker: Context switch. */

/* ---- Synchronization trace markers (do not change values) ---- */
#define MUTEX_LOCKED_MARKER           11 /**< Marker: mutex locked. */
#define MUTEX_UNLOCKED_MARKER         12 /**< Marker: mutex unlocked. */
#define SEMAPHORE_TAKE_MARKER         21 /**< Marker: semaphore take. */
#define SEMAPHORE_GIVE_MARKER         22 /**< Marker: semaphore give. */

/* ---- Task blocking reasons (used in TCB state transitions) ---- */
#define NO_BLOCKING               0 /**< Task is not blocked. */
#define BLOCK_FOR_SEMAPHORE_WAITING  1 /**< Blocked while waiting for a semaphore. */
#define BLOCK_FOR_MUTEX_WAITING      2 /**< Blocked while waiting for a mutex. */
#define BLOCK_FOR_DELAY              3 /**< Blocked due to timed delay/sleep. */

/* ---- Feature logging toggles: 0 = disabled, 1 = enabled ---- */
/**
 * @note Keep ISR logging disabled on STM32L4: logging inside `PendSV`/ISRs
 *       has caused hard faults in this project.
 */
#define ENABLE_LOGGING_IN_ISR              0 /**< Logging inside ISRs. */
#define ENABLE_LOGGING_IN_MQUEUE           1 /**< Logging for message queues. */
#define ENABLE_LOGGING_IN_MUTEX            1 /**< Logging for mutex operations. */
#define ENABLE_LOGGING_IN_SEMAPHORE        1 /**< Logging for semaphore operations. */
#define ENABLE_LOGGING_IN_AUDIO_PROCESSING 1 /**< Logging for audio pipeline. */
#define ENABLE_LOGGING_IN_SCHEDULING       1 /**< Logging for scheduler core. */
#define ENABLE_LOGGING_IN_DELAY            1

#endif // RTOS_CONF_H
