/**
* @file    delay.c
 * @brief   Software delay utilities using soft timers for RTOS tasks.
 * @ingroup Delay
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

#include <stdbool.h>
#include <stdint.h>
#include "sync/delay.h"
#include "scheduling/sched.h"
#include "stm32l4xx_hal.h"
#include "tasks/task.h"
#include "SEGGER_SYSVIEW.h"

SoftTimer_t soft_timers[MAX_SOFT_TIMERS] = {0};


void delay_blocking(uint32_t ms) {
    // Log the start of the blocking delay
    DELAY_LOGF("Delay Blocking Start: req=%u ms", (unsigned)ms);

    // Get the current timestamp for drift measurement
    unsigned long t0 = SEGGER_SYSVIEW_GET_TIMESTAMP();

    // Get the current tick count
    uint32_t ticks = HAL_GetTick();
    // Busy-wait loop until the requested delay has elapsed
    while ((HAL_GetTick() - ticks) < ms) {
        // Busy wait
    }

    // Get the timestamp after the delay
    unsigned long t1 = SEGGER_SYSVIEW_GET_TIMESTAMP();
    unsigned long delta = (unsigned long)(t1 - t0);

    // If timestamp frequency is available, calculate elapsed time and drift
    if (SEGGER_SYSVIEW_TIMESTAMP_FREQ) {
        uint32_t elapsed_ms = (uint32_t)(((uint64_t)delta * 1000ULL) / (uint64_t)SEGGER_SYSVIEW_TIMESTAMP_FREQ);
        uint32_t drift = elapsed_ms - ms;
        DELAY_LOGF("Delay Blocking End: elapsed=%u ms (req=%u, drift=%d ms)",
                   (unsigned)elapsed_ms, (unsigned)ms, (int)drift);
    }
}

void delay_non_blocking(TCB_sctTCB_t* task, uint32_t ms) {
    // Search for a free software timer slot
    for (int i = 0; i < MAX_SOFT_TIMERS; i++) {
        if (!soft_timers[i].active) {
            // Initialize the software timer for the task
            soft_timers[i].active = true;
            soft_timers[i].ticks_remaining = ms;
            soft_timers[i].task = task;
            soft_timers[i].start_ms = HAL_GetTick();
            soft_timers[i].req_ms = ms;

            // Log the start of the non-blocking delay
            DELAY_LOGF("Delay Non-Blocking Start: task=%u, req=%u ms, start=%u ms",
                       get_current_task()->u8TaskId,
                       (unsigned)ms,
                       (unsigned)soft_timers[i].start_ms);
            // Block the task and trigger a scheduler tick
            change_task_state(task, TaskState_Blocked, BLOCK_FOR_DELAY);
            scheduler_tick();
            // Calculate and log the elapsed time after the delay
            uint32_t elapsed = HAL_GetTick() - soft_timers[i].start_ms;
            DELAY_LOGF("Delay Non-Blocking End: task=%u elapsed=%u ms (req=%u)",
                       soft_timers[i].task->u8TaskId,
                       (unsigned)elapsed,
                       (unsigned)soft_timers[i].req_ms);
            return;
        }
    }
}

bool delay_tick(void) {
    bool woke_any = false;
    // Iterate through all software timers
    for (int i = 0; i < MAX_SOFT_TIMERS; i++) {
        if (soft_timers[i].active) {
            // Decrement the remaining ticks if timer is active
            if (soft_timers[i].ticks_remaining > 0) {
                soft_timers[i].ticks_remaining--;
            }
            // If timer has expired
            if (soft_timers[i].ticks_remaining == 0) {
                soft_timers[i].active = false;
                if (soft_timers[i].task) {
                    // Wake up the associated task
                    change_task_state(soft_timers[i].task, TaskState_Ready, NO_BLOCKING);
                }
                soft_timers[i].task = NULL;
                woke_any = true;
            }
        }
    }
    // Return true if any task was woken up
    return woke_any;
}
