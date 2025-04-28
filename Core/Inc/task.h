//
// Created by luca on 28.04.25.
//

#ifndef RTOS_TASK_H
#define RTOS_TASK_H

#include <stdint.h>

#define TCB_TASK_STACK_SIZE                 ( 128u )

typedef enum {
    TASK_READY,
    TASK_RUNNING,
    TASK_BLOCKED,
    TASK_SUSPENDED
} TCB_TaskState_t;

typedef struct{
    uint8_t task_id;
    uint8_t priority;

    TCB_TaskState_t state;
    uint32_t stack[TCB_TASK_STACK_SIZE];
    uint32_t u32TaskSP;

    uint8_t time_slice;
} TCB_t;


// create a task object
TCB_t task_create(void (*func)(void*), uint8_t priority, void* args);

// delete a task object
void task_delete(uint8_t task_id);

uint8_t get_task_id(void);

TCB_t get_task_tcb(uint8_t task_id);

uint8_t get_task_prio(void);




#endif //RTOS_TASK_H
