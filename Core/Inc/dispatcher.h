//
// Created by luca on 28.04.25.
//

#ifndef RTOS_DISPATCHER_H
#define RTOS_DISPATCHER_H

#include "task.h"

void dispatch(TCB_t* current_task, TCB_t* next_task);

void save_context(TCB_t* task);

void load_context(TCB_t* task);

void context_switch();

#endif //RTOS_DISPATCHER_H
