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

void delay_non_blocking(TCB_t* task, uint32_t ms) {
    for (int i = 0; i < MAX_SOFT_TIMERS; i++) {
        if (!soft_timers[i].active) {
            soft_timers[i].active = true;
            soft_timers[i].ticks_remaining = ms;
            soft_timers[i].task = task;
            change_task_state(task, TASK_BLOCKED, BLOCK_FOR_DELAY);
            scheduler_tick();
            return;
        }
    }
}

