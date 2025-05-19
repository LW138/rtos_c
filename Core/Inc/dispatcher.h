//
// Created by luca on 28.04.25.
//

#ifndef RTOS_DISPATCHER_H
#define RTOS_DISPATCHER_H

#include "task.h"
#include "stdbool.h"


extern volatile bool first_switch;

void context_switch();

void trigger_pendsv(void);

void init_pendsv(void);

#endif //RTOS_DISPATCHER_H
