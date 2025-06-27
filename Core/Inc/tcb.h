//
// Created by luca on 05.05.25.
//

#ifndef RTOS_TCB_H
#define RTOS_TCB_H

#include <stdint.h>

#define TCB_TASK_STACK_SIZE                 ( 256u )

typedef enum {
    TASK_READY,
    TASK_RUNNING,
    TASK_BLOCKED,
    TASK_SUSPENDED
} TCB_TaskState_t;

typedef struct{
    uint8_t task_id;
    uint8_t priority;
    uint32_t* task_sp;
    TCB_TaskState_t state;
    uint32_t time_slice;
    uint32_t stack[TCB_TASK_STACK_SIZE];
    void (*task_func)(void*);
} TCB_t;

#endif //RTOS_TCB2_H
