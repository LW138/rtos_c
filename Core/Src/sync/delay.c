//
// Created by Niklas Rotter on 03.08.25.
//

#include "sync/delay.h"

#include <stdbool.h>
#include <stdint.h>

#include "scheduling/sched.h"
#include "SEGGER_SYSVIEW_Conf.h"
#include "stm32l4xx_hal.h"
#include "tasks/task.h"


SoftTimer_t soft_timers[MAX_SOFT_TIMERS] = {0};


void delay_blocking(uint32_t ms) {
    uint32_t start = HAL_GetTick();
    while ((HAL_GetTick() - start) < ms) {
        // Busy wait
    }
}

void delay_non_blocking(TCB_sctTCB_t* task, uint32_t ms) {
    for (int i = 0; i < MAX_SOFT_TIMERS; i++) {
        if (!soft_timers[i].active) {
            soft_timers[i].active = true;
            soft_timers[i].ticks_remaining = ms;
            soft_timers[i].task = task;
            change_task_state(task, TaskState_Blocked, BLOCK_FOR_DELAY);
            scheduler_tick();
            return;
        }
    }
}

bool delay_tick(void) {
    bool woke_any = false;
    for (int i = 0; i < MAX_SOFT_TIMERS; i++) {
        if (soft_timers[i].active) {
            if (soft_timers[i].ticks_remaining > 0) {
                soft_timers[i].ticks_remaining--;
            }
            if (soft_timers[i].ticks_remaining == 0) {
                // Wake the associated task
                soft_timers[i].active = false;
                if (soft_timers[i].task) {
                    change_task_state(soft_timers[i].task, TaskState_Ready, NO_BLOCKING);
                }
                soft_timers[i].task = NULL;
                woke_any = true;
            }
        }
    }
    return woke_any;
}
