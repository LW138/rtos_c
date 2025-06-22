//
// Created by luca on 26.05.25.
//

#ifndef RTOS_SEMAPHOR_H
#define RTOS_SEMAPHOR_H

#include <stdint.h>
#include <tcb.h>


// this struct is used to indicate the status of a operation on a semaphore
typedef enum{
    SEMAPHORE_ACCESS_GRANTED,
    SEMAPHORE_ACCESS_DENIED,
    SEMAPHORE_GIVEN,
    SEMAPHORE_WAITING,
    SEMAPHORE_ERROR,
} Semaphore_AccessStatus_t;

// this enum is used to indicate the internal status of a semaphore
typedef enum{
    SEMAPHORE_AVAILABLE,
    SEMAPHORE_TAKEN,
    SEMAPHORE_DELETED
} Semaphore_InternalStatus_t;

// this enum is used to indicate the type of a semaphore
typedef enum{
    BINARY_SEMAPHORE,
    COUNTING_SEMAPHORE
} Semaphore_Type_t;

// this struct is used to represent a task that is waiting for a semaphore
typedef struct Semaphore_WaitingTask {
    TCB_t* task; // pointer to the task that is waiting for the semaphore
    struct Semaphore_WaitingTask* next; // pointer to the next task in the waiting queue
} Semaphore_WaitingTask_t;


// this struct is used to represent a semaphore
typedef struct {
    Semaphore_Type_t type; // type of the semaphore (binary or counting)
    Semaphore_InternalStatus_t status; // status of the semaphore
    uint8_t max_count; // maximum count for counting semaphores
    uint8_t count; // current count for counting semaphores
    Semaphore_WaitingTask_t* waiting_task; // linked list of tasks waiting for the semaphore
} Semaphore_t;


void create_binary_semaphore(Semaphore_t* sem);

void create_counting_semaphore(Semaphore_t* sem, uint8_t max_count);

Semaphore_AccessStatus_t take_semaphore(Semaphore_t* sem, TCB_t* requesting_task);

Semaphore_AccessStatus_t give_semaphore(Semaphore_t* sem);

void flush_semaphore(Semaphore_t* sem);

void info_semaphore(Semaphore_t* sem);

void delete_semaphore(Semaphore_t* sem);

#endif //RTOS_SEMAPHOR_H
