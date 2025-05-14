//
// Created by luca on 28.04.25.
//

#ifndef RTOS_TASK_H
#define RTOS_TASK_H

// System includes
#include <stdint.h>

// Local includes
#include "tcb.h"
#include "task.h"
#include "task_manager.h"

#define DEFAULT_TASK_TIME_SLICE_IN_SECONDS 1


// we assume that task_id and priority can be hard codeded because the number of tasks is fixed.
// that is why we did not implement an automatic id generation logic
void task_create(TCB_t* task, void (*task_func)(void*), uint8_t task_id, uint8_t priority, void* args);

void change_task_state(TCB_t* task, TCB_TaskState_t state);

void delete_task(TCB_t* task);

void init_stack(TCB_t* task, void (*task_func)(void*), void* args);

void init_tasks();


#endif //RTOS_TASK_H
