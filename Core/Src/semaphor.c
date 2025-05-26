//
// Created by luca on 26.05.25.
//

#include "semaphor.h"
#include <stddef.h>
#include <stdlib.h>
#include <cmsis_gcc.h>

// Function to create a binary semaphore
void create_binary_semaphore(Semaphore_t* sem) {
    // Initialize the semaphore
    sem->type = BINARY_SEMAPHORE; // default to binary semaphore
    sem->status = SEMAPHORE_AVAILABLE;
    sem->max_count = 1; // default for binary semaphore
    sem->count = 1; // initial count
    sem->waiting_task = NULL; // no tasks waiting initially
}


// Function to create a counting semaphore with a specified maximum count
void create_counting_semaphore(Semaphore_t* sem, uint8_t max_count) {
    // Initialize the counting semaphore
    sem->type = COUNTING_SEMAPHORE;
    sem->status = SEMAPHORE_AVAILABLE;
    sem->max_count = max_count; // set the maximum count
    sem->count = max_count; // initial count is max count
    sem->waiting_task = NULL; // no tasks waiting initially
}


// Function to take a semaphore
Semaphore_AccessStatus_t take_semaphore(Semaphore_t* sem, TCB_t* requesting_task) {
    //disbale interrupts
    __disable_irq();

    // 1. Check if the semaphore is already deleted
    if (sem->status == SEMAPHORE_DELETED) {
        __enable_irq();
        return SEMAPHORE_ERROR;
    }

    // 2. if the semaphore has still capacity, then take it
    if (sem->count > 0) {
        sem->count--;

        // set the status to taken if count reaches zero
        if (sem->count == 0) {
            sem->status = SEMAPHORE_TAKEN;
        }

        __enable_irq();
        return SEMAPHORE_ACCESS_GRANTED;
    }

    // 3. if there is no capacity left, then add the task to the waiting queue
    __enable_irq();
    Semaphore_WaitingTask_t* new_waiting_task = malloc(sizeof(Semaphore_WaitingTask_t));
    __disable_irq();
    if (!new_waiting_task) {
        __enable_irq();
        return SEMAPHORE_ERROR;
    }

    // Initialize the new waiting task
    new_waiting_task->task = requesting_task;
    new_waiting_task->next = NULL;

    // If there are no waiting tasks, create a new waiting task
    if (sem->waiting_task == NULL) {
        sem->waiting_task = new_waiting_task;
    } else {
        // else find the correct position to insert the new waiting task based on priority (higher priority value means lower priority)
        Semaphore_WaitingTask_t* current = sem->waiting_task;
        Semaphore_WaitingTask_t* previous = NULL;

        while (current != NULL && current->task->priority <= requesting_task->priority) {
            previous = current;
            current = current->next;
        }

        if (previous == NULL) {
            // add to the beginning of the waiting list (make only sense if the new task has higher priority than the first waiting task)
            new_waiting_task->next = sem->waiting_task;
            sem->waiting_task = new_waiting_task;
        } else {
            // add to the middle or end of the waiting list
            previous->next = new_waiting_task;
            new_waiting_task->next = current;
        }
    }

    // block the task until semaphore is available
    requesting_task->state = TASK_BLOCKED;

    __enable_irq();
    return SEMAPHORE_WAITING;
}


// Function to give a semaphore
Semaphore_AccessStatus_t give_semaphore(Semaphore_t* sem) {
    //disbale interrupts
    __disable_irq();

    /// 1. Check if the semaphore is already deleted
    if (sem->status == SEMAPHORE_DELETED) {
        __enable_irq();
        return SEMAPHORE_ERROR; // semaphore is deleted
    }

    /* 2. If there are tasks waiting for the semaphore, wake up the first task in the waiting queue
    and adapt the waiting list accordingly. If there are no tasks waiting, then increase the count of the semaphore to
    indicate that the semaphore has one more resource available. */
    if (sem->waiting_task != NULL){
        Semaphore_WaitingTask_t* waking_task = sem->waiting_task;
        sem->waiting_task = waking_task->next; // remove the first task from the waiting queue
        waking_task->task->state = TASK_READY; // set the task state to ready
        __enable_irq();
        free(waking_task); // free the memory of the waking task
        __disable_irq();
    } else {
        if (sem->count < sem->max_count) {
            sem->count++;
        }
    }

    if (sem->count > 0) {
        sem->status = SEMAPHORE_AVAILABLE;
    }

    __enable_irq();
    return SEMAPHORE_GIVEN; // indicate that the semaphore has been given
}


// Function to flush a semaphore, clearing all waiting tasks and resetting the semaphore
void flush_semaphore(Semaphore_t* sem) {
    if (sem->status == SEMAPHORE_DELETED) {
        return; // nothing to flush if the semaphore is already
    }

    // free all waiting tasks
    Semaphore_WaitingTask_t* current = sem->waiting_task;
    while (current != NULL) {
        Semaphore_WaitingTask_t* next = current->next;
        free(current);
        current = next;
    }
    sem->waiting_task = NULL; // reset the waiting queue
    sem->count = sem->max_count; // reset the count to max count
    sem->status = SEMAPHORE_AVAILABLE; // reset the status
}

void info_semaphore(Semaphore_t* sem) {
    //TODO implement a function to print the semaphore information
    return;
}


/* Function to delete a semaphore, freeing all waiting tasks and resetting the semaphore
 After this function the semaphore should not be used anymore or needs to be recreated */
void delete_semaphore(Semaphore_t* sem) {
    if (sem->status == SEMAPHORE_DELETED) {
        return; // already deleted, nothing to do
    }
    // free all waiting tasks
    flush_semaphore(sem);
    sem->status = SEMAPHORE_DELETED;
}