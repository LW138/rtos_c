//
// Created by luca on 26.05.25.
//

#ifndef RTOS_MUTEX_H
#define RTOS_MUTEX_H

#include "tcb.h"
#include <stdint.h>

// #define MUTEX_LOCKED_EVENT_ID 1

static uint8_t mutex_id_counter = 0; // global counter for mutex IDs

typedef enum{
    MUTEX_ACCESS_GRANTED,
    MUTEX_ACCESS_DENIED,
    MUTEX_UNLOCKED,
    MUTEX_WAITING,
    MUTEX_ERROR,
} Mutex_AccessStatus_t;

typedef enum{
    MUTEX_AVAILABLE,
    MUTEX_LOCKED,
    MUTEX_DELETED
} Mutex_Status_t;

typedef struct Mutex_WaitingTask {
    TCB_t* task; // pointer to the task that is waiting for the mutex
    struct Mutex_WaitingTask* next; // pointer to the next task in the waiting queue
} Mutex_WaitingTask_t;

typedef struct{
    uint8_t id;
    Mutex_Status_t status; // indicates if the mutex is locked or not
    TCB_t* owner; // pointer to the task that owns the mutex
    Mutex_WaitingTask_t* waiting_task; // pointer to the task that is waiting for the mutex
    uint8_t original_priority; // original priority of the mutex owner (for priority inheritance)
} Mutex_t;


void create_mutex(Mutex_t* mutex);

Mutex_AccessStatus_t lock_mutex_blocking(Mutex_t* mutex, TCB_t* requesting_task);

Mutex_AccessStatus_t unlock_mutex_blocking(Mutex_t* mutex, TCB_t* requesting_task);

Mutex_AccessStatus_t lock_mutex_non_blocking(Mutex_t* mutex, TCB_t* requesting_task);

Mutex_AccessStatus_t unlock_mutex_non_blocking(Mutex_t* mutex, TCB_t* requesting_task);

void info_mutex(Mutex_t* mutex);

void delete_mutex(Mutex_t* mutex);

#endif //RTOS_MUTEX_H
