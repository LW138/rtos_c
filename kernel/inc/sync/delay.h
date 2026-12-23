/**
 * @file    delay.h
 * @brief   Software delay utilities using soft timers for RTOS tasks.
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-03
 *
 * Provides blocking and non-blocking delay primitives. The non-blocking
 * delay leverages a fixed pool of soft timers and the system tick to
 * block a task and re-queue it as READY after the requested interval.
 */

#ifndef DELAY_H
#define DELAY_H

#include <stdbool.h>
#include <stdint.h>
#include "tasks/tcb.h"
#include "config/conf.h" // For ENABLE_LOGGING_IN_DELAY


/**
 * @def MAX_SOFT_TIMERS
 * @brief Maximum number of concurrent soft timers available for non-blocking delays.
 */
#define MAX_SOFT_TIMERS 8

#if ENABLE_LOGGING_IN_DELAY
#define DELAY_LOGF(fmt, ...) SEGGER_SYSVIEW_PrintfHost("[DELAY]: " fmt, ##__VA_ARGS__)
#else
#define DELAY_LOGF(fmt, ...) do {} while (0)
#endif

/**
 * @brief Soft timer entry used by the non-blocking delay mechanism.
 *
 * Each active soft timer counts down in the SysTick handler and, on expiry,
 * wakes the associated task by setting it to TaskState_Ready.
 */
typedef struct {
    bool active;                 /**< True if this timer slot is in use. */
    uint32_t ticks_remaining;    /**< Remaining ticks (typically milliseconds) until expiry. */
    TCB_sctTCB_t* task;         /**< Task to wake when the timer expires. */
    uint32_t start_ms;          /**< Start time in milliseconds (SysTick time base). */
    uint32_t req_ms;            /**< Requested duration in milliseconds for this timer. */
} SoftTimer_t;

/**
 * @brief Soft timer pool used by the delay subsystem.
 */
extern SoftTimer_t soft_timers[MAX_SOFT_TIMERS];

/**
 * @brief Busy-wait delay. Blocks the CPU for the specified time.
 * @param ms Duration in milliseconds.
 *
 * Note: This function spins until the time elapses and does not yield the CPU.
 * Prefer delay_non_blocking() inside tasks to allow other tasks to run.
 */
void delay_blocking(uint32_t ms);

/**
 * @brief Non-blocking delay for a task using a soft timer.
 * @param task Pointer to the task to be blocked for the duration.
 * @param ms   Duration in milliseconds (SysTick time base).
 *
 * The task is moved to TaskState_Blocked and will be set to TaskState_Ready once the
 * timer expires. Requires delay_tick() to be called periodically from SysTick.
 */
void delay_non_blocking(TCB_sctTCB_t* task, uint32_t ms);

/**
 * @brief Advances all active soft timers by one tick.
 * @return true if at least one task was woken (moved to READY), false otherwise.
 *
 * Intended to be called from the SysTick handler at a 1 ms period (or the
 * system tick period used by the HAL). When a timer reaches zero, the
 * associated task is marked READY.
 */
bool delay_tick(void);

#endif //DELAY_H
