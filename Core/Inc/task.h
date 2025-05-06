//
// Created by luca on 28.04.25.
//

#ifndef RTOS_TASK_H
#define RTOS_TASK_H

// System includes
#include <stdint.h>

// Local includes
#include "tcb.h"
#include "sched.h"
#include "task.h"

#define DEFAULT_TASK_TIME_SLICE_IN_SECONDS 1


// we assume that task_id and priority can be hard codeded because the number of tasks is fixed.
// that is why we did not implement an automatic id generation logic
TCB_t task_create(void (*func)(void*), uint8_t task_id, uint8_t priority, void* args);

// delete a task object
void task_delete(uint8_t task_id);

// get the task control block of a task
TCB_t* get_task_tcb(uint8_t task_id);

void set_time_slice(uint8_t task_id, uint8_t time_slice);




#endif //RTOS_TASK_H
