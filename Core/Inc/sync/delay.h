//
// Created by Niklas Rotter on 03.08.25.
//

#ifndef DELAY_H
#define DELAY_H

#define MAX_SOFT_TIMERS 8

#include <stdbool.h>
#include <stdint.h>
#include "tasks/tcb.h"

typedef struct {
    bool active;
    uint32_t ticks_remaining;
    TCB_t* task;
} SoftTimer_t;

extern SoftTimer_t soft_timers[MAX_SOFT_TIMERS];


void delay_blocking(uint32_t ms);
void delay_non_blocking(TCB_t* task, uint32_t ms);

#endif //DELAY_H
