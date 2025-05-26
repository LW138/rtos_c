//
// Created by luca on 28.04.25.
//

#ifndef RTOS_TASK_H
#define RTOS_TASK_H

// System includes
#include <stdint.h>

// Local includes
#include "tcb.h"


// we assume that task_id and priority can be hard codeded because the number of tasks is fixed.
// that is why we did not implement an automatic id generation logic
void task_create(TCB_t* task, void (*task_func)(void*), uint8_t task_id, uint8_t priority, uint32_t burst_time, void* args);
void init_stack(TCB_t* task, void (*task_func)(void*), void* args);



#endif //RTOS_TASK_H
