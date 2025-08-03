#ifndef BINARY_SEMAPHORE_H
#define BINARY_SEMAPHORE_H

#include <stdint.h>
#include "task.h" // Für TCB_t

typedef enum {
    SEMAPHORE_AVAILABLE,
    SEMAPHORE_TAKEN,
    SEMAPHORE_DELETED
} SemaphoreStatus_t;

typedef struct Semaphore_WaitingTask_t {
    TCB_t* task;
    struct Semaphore_WaitingTask_t* next;
} Semaphore_WaitingTask_t;

typedef struct {
    SemaphoreStatus_t status;
    Semaphore_WaitingTask_t* waiting_task;
} Semaphore_t;

typedef enum {
    SEMAPHORE_ACCESS_GRANTED,
    SEMAPHORE_WAITING,
    SEMAPHORE_ERROR
} Semaphore_AccessStatus_t;

void Semaphore_Create(Semaphore_t* sem);
void Semaphore_Taken(Semaphore_t* sem);
void Semaphore_Delete(Semaphore_t* sem);
Semaphore_AccessStatus_t Semaphore_Acquire_Blocking(Semaphore_t* sem, TCB_t* requesting_task);
Semaphore_AccessStatus_t Semaphore_Acquire_Non_Blocking(Semaphore_t* sem, TCB_t* requesting_task);
Semaphore_AccessStatus_t Semaphore_Release(Semaphore_t* sem);
void Semaphore_Flush(Semaphore_t* sem);
void Semaphore_Info(Semaphore_t* sem);

#endif // BINARY_SEMAPHORE_H
