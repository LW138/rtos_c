/**
* @file    mutex.c
 * @brief   Mutex implementation for RTOS
 * @ingroup Mutex
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/


#include "sync/mutex.h"
#include "tasks/task.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "cmsis_gcc.h"
#include "SEGGER_SYSVIEW.h"

void create_mutex(Mutex_t* mutex) {
    MUTEX_LOGF("Creating mutex with ID %d", mutex_id_counter);
    // Initialize the mutex
    mutex->id = mutex_id_counter++; // increment the global mutex ID counter
    mutex->status = MUTEX_AVAILABLE;
    mutex->owner = NULL; // no owner initially
    mutex->waiting_task = NULL; // no tasks waiting initially
}

Mutex_AccessStatus_t lock_mutex_blocking(Mutex_t* mutex, TCB_sctTCB_t* requesting_task) {
    MUTEX_LOGF("Task %u requests blocking lock", (unsigned int) requesting_task->u8TaskId);
    //disable interrupts to ensure atomic access to the mutex
    __disable_irq();

    // 1. check if the mutex is already deleted
    if (mutex->status == MUTEX_DELETED) {
        MUTEX_LOGF("Lock failed - mutex deleted");
        __enable_irq();
        return MUTEX_ERROR;
    }

    // 2. If the mutex is available, lock it
    if (mutex->status == MUTEX_AVAILABLE) {
        MUTEX_LOGF("Mutex available, Locked by task %u", (unsigned int) requesting_task->u8TaskId);
        mutex->status = MUTEX_LOCKED;
        MUTEX_MARK(MUTEX_LOCKED_MARKER );

        mutex->owner = requesting_task;
        __enable_irq();
        return MUTEX_ACCESS_GRANTED;
    }

    // 3. Check if the same task is trying to lock the mutex it already owns
    if (mutex->owner->u8TaskId == requesting_task->u8TaskId) {
        __enable_irq();
        MUTEX_LOGF("Mutex request requested by owning task");
        return MUTEX_ACCESS_GRANTED; // Already owns it
    }

    // 4. Check if the reqesting task is already in the waiting queue
    Mutex_WaitingTask_t* current_waiting_task = mutex->waiting_task;
    if (mutex->waiting_task != NULL) {
        while (current_waiting_task != NULL && current_waiting_task->task != requesting_task)
        {
            current_waiting_task = current_waiting_task->next;
        }

    }
    // If the task is already waiting, we can return MUTEX_WAITING
    if (current_waiting_task != NULL) {
        __enable_irq();
        MUTEX_LOGF("Mutex request requested by already waiting task");
        change_task_state(requesting_task, TaskState_Blocked, BLOCK_FOR_MUTEX_WAITING); // set the task state to blocked
        return MUTEX_WAITING; // Task is already waiting for the mutex
    }

    // 5. If the mutex is already locked, add the task to the waiting queue
    __enable_irq();
    Mutex_WaitingTask_t* new_waiting_task = malloc(sizeof(Mutex_WaitingTask_t));
    __disable_irq();
    if (!new_waiting_task) {
        __enable_irq();
        return MUTEX_ERROR;
    }

    // Initialize the new waiting task
    new_waiting_task->task = requesting_task;
    new_waiting_task->next = NULL;

    // If there are no waiting tasks, create a new waiting task
    if (mutex->waiting_task == NULL) {
        MUTEX_LOGF("Mutex waiting task list was empty, adding new task %u", (unsigned int) requesting_task->u8TaskId);
        mutex->waiting_task = new_waiting_task;
    } else {
        // find the correct position to insert the new waiting task based on priority (higher priority value means lower priority)
        Mutex_WaitingTask_t* current = mutex->waiting_task;
        Mutex_WaitingTask_t* previous = NULL;

        while (current != NULL && current->task->u8TaskPrio <= requesting_task->u8TaskPrio) {
            previous = current;
            current = current->next;
        }

        if (previous == NULL) {
            // add to the beginning of the waiting list (make only sense if the new task has higher priority than the first waiting task)
            new_waiting_task->next = mutex->waiting_task;
            mutex->waiting_task = new_waiting_task;
        } else {
            // add to the middle or end of the waiting list
            previous->next = new_waiting_task;
            new_waiting_task->next = current;
        }
    }

    // block the task until the mutex is available
    MUTEX_LOGF("Mutex request requested by task %u, block the task until mutex is available again", (unsigned int) requesting_task->u8TaskId);
    change_task_state(requesting_task, TaskState_Blocked, BLOCK_FOR_MUTEX_WAITING);
    //requesting_task->state = TaskState_Blocked;

    __enable_irq();
    return MUTEX_WAITING;
}

Mutex_AccessStatus_t unlock_mutex_blocking(Mutex_t* mutex, TCB_sctTCB_t* requesting_task) {
    MUTEX_LOGF("Task %u requests unlock", (unsigned int) requesting_task->u8TaskId);
    __disable_irq();

    // 1. check if the mutex is already deleted
    if (mutex->status == MUTEX_DELETED) {
        MUTEX_LOGF("Unlock failed - mutex deleted");
        __enable_irq();
        return MUTEX_ERROR;
    }

    if (mutex->owner == NULL) {
        MUTEX_LOGF("Unlock failed - no owner");
        __enable_irq();
        return MUTEX_ERROR;
    }

    // 2. check if the requesting task is the owner of the mutex
    if (mutex->owner->u8TaskId != requesting_task->u8TaskId) {
        MUTEX_LOGF("Unlock denied - not owner");
        __enable_irq();
        return MUTEX_ACCESS_DENIED; // access denied, only the owner can unlock the mutex
    }

    // 3. If there are tasks waiting for the mutex, wake up the first task in the waiting queue
    if (mutex->waiting_task != NULL) {
        Mutex_WaitingTask_t* waking_task = mutex->waiting_task;
        MUTEX_LOGF("Waking task %u", (unsigned int) waking_task->task->u8TaskId);
        mutex->waiting_task = waking_task->next; // remove the first task from the waiting queue
        change_task_state(waking_task->task, TaskState_Ready, NO_BLOCKING); // set the waking task state to ready
        mutex->owner = waking_task->task; // set the owner to the waking task
        __enable_irq();
        free(waking_task); // free the memory of the waking task
    } else {
        MUTEX_LOGF("Mutex released - no waiting tasks");
        mutex->status = MUTEX_AVAILABLE; // set the mutex to available
        MUTEX_MARK(MUTEX_UNLOCKED_MARKER );
        mutex->owner = NULL; // clear the owner
        __enable_irq();
    }

    return MUTEX_UNLOCKED; // access granted, mutex unlocked successfully
}

Mutex_AccessStatus_t lock_mutex_non_blocking(Mutex_t* mutex, TCB_sctTCB_t* requesting_task) {
    MUTEX_LOGF("Task %u requests non-blocking lock", (unsigned int) requesting_task->u8TaskId);
    //disable interrupts to ensure atomic access to the mutex
    __disable_irq();

    // 1. check if the mutex is already deleted
    if (mutex->status == MUTEX_DELETED) {
        MUTEX_LOGF("Non-blocking lock failed - mutex deleted");
        __enable_irq();
        return MUTEX_ERROR;
    }

    // 2. If the mutex is available, lock it
    if (mutex->status == MUTEX_AVAILABLE) {
        MUTEX_LOGF("Non-blocking lock granted to task %u", (unsigned int) requesting_task->u8TaskId);
        MUTEX_MARK(MUTEX_LOCKED_MARKER );

        mutex->status = MUTEX_LOCKED;
        mutex->owner = requesting_task;
        __enable_irq();
        return MUTEX_ACCESS_GRANTED;
    }
    
    // 3. Check if the same task is trying to lock the mutex it already owns
    if (mutex->owner->u8TaskId == requesting_task->u8TaskId) {
        MUTEX_LOGF("Non-blocking lock - already owner");
        __enable_irq();
        return MUTEX_ACCESS_GRANTED; // Already owns it
    }

    // 4. Check if the reqesting task is already in the waiting queue
    Mutex_WaitingTask_t* current_waiting_task = mutex->waiting_task;
    if (mutex->waiting_task != NULL) {
        while (current_waiting_task != NULL && current_waiting_task->task != requesting_task)
        {
            current_waiting_task = current_waiting_task->next;
        }

    }
    // If the task is already waiting, we can return MUTEX_WAITING
    if (current_waiting_task != NULL) {
        __enable_irq();
        return MUTEX_WAITING; // Task is already waiting for the mutex
    }

    // 5. If the mutex is already locked, add the task to the waiting queue
    __enable_irq();
    Mutex_WaitingTask_t* new_waiting_task = malloc(sizeof(Mutex_WaitingTask_t));
    __disable_irq();
    if (!new_waiting_task) {
        __enable_irq();
        return MUTEX_ERROR;
    }

    // Initialize the new waiting task
    new_waiting_task->task = requesting_task;
    new_waiting_task->next = NULL;

    // If there are no waiting tasks, create a new waiting task
    if (mutex->waiting_task == NULL) {
        mutex->waiting_task = new_waiting_task;
    } else {
        // find the correct position to insert the new waiting task based on priority (higher priority value means lower priority)
        Mutex_WaitingTask_t* current = mutex->waiting_task;
        Mutex_WaitingTask_t* previous = NULL;

        while (current != NULL && current->task->u8TaskPrio <= requesting_task->u8TaskPrio) {
            previous = current;
            current = current->next;
        }

        if (previous == NULL) {
            // add to the beginning of the waiting list (make only sense if the new task has higher priority than the first waiting task)
            new_waiting_task->next = mutex->waiting_task;
            mutex->waiting_task = new_waiting_task;
        } else {
            // add to the middle or end of the waiting list
            previous->next = new_waiting_task;
            new_waiting_task->next = current;
        }
    }

    MUTEX_LOGF("Non-blocking lock failed - mutex busy");
    __enable_irq();
    return MUTEX_WAITING;
}

Mutex_AccessStatus_t unlock_mutex_non_blocking(Mutex_t* mutex, TCB_sctTCB_t* requesting_task) {
    MUTEX_LOGF("Task %u requests non-blocking unlock", (unsigned int) requesting_task->u8TaskId);
    __disable_irq();

    // 1. check if the mutex is already deleted
    if (mutex->status == MUTEX_DELETED) {
        MUTEX_LOGF("Non-blocking unlock failed - mutex deleted");
        __enable_irq();
        return MUTEX_ERROR;
    }

    if (mutex->owner == NULL) {
        MUTEX_LOGF("Non-blocking unlock failed - no owner");
        __enable_irq();
        return MUTEX_ERROR;
    }

    // 2. check if the requesting task is the owner of the mutex
    if (mutex->owner->u8TaskId != requesting_task->u8TaskId) {
        MUTEX_LOGF("Non-blocking unlock denied - not owner");
        __enable_irq();
        return MUTEX_ACCESS_DENIED; // access denied, only the owner can unlock the mutex
    }

    // 3. If there are tasks waiting for the mutex, wake up the first task in the waiting queue
    if (mutex->waiting_task != NULL) {
        Mutex_WaitingTask_t* waking_task = mutex->waiting_task;
        MUTEX_LOGF("Non-blocking unlock - waking task %u", (unsigned int) waking_task->task->u8TaskId);
        mutex->waiting_task = waking_task->next; // remove the first task from the waiting queue
        mutex->owner = waking_task->task; // set the owner to the waking task
        __enable_irq();
        free(waking_task); // free the memory of the waking task
    } else {
        MUTEX_LOGF("Non-blocking unlock - mutex released");
        MUTEX_MARK(MUTEX_UNLOCKED_MARKER );

        mutex->status = MUTEX_AVAILABLE; // set the mutex to available
        mutex->owner = NULL; // clear the owner
        __enable_irq();
    }

    return MUTEX_UNLOCKED; // access granted, mutex unlocked successfully
}

void info_mutex(Mutex_t* mutex) {
    if (mutex == NULL) {
        SEGGER_SYSVIEW_PrintfHost("Mutex is NULL");
        return;
    }

    uint8_t mutex_id = mutex->id;
    uint8_t owner_id;
    uint8_t owner_priority;

    mutex_id = mutex->id;

    if (mutex->owner != NULL) {
        owner_id = mutex->owner->u8TaskId;
        owner_priority = mutex->owner->u8TaskPrio;
    } else {
        owner_id = 0; // No owner
        owner_priority = 0; // No owner
    }

    MUTEX_LOGF("Mutex Info: ID: %u, Owner: Task %u (Prio %u)",
               (unsigned int)mutex_id, (unsigned int)owner_id, (unsigned int)owner_priority);


    switch (mutex->status) {
        case MUTEX_AVAILABLE:
            MUTEX_LOGF("Mutex Status: AVAILABLE");
            break;
        case MUTEX_LOCKED:
            MUTEX_LOGF("Mutex Status: LOCKED by Task %u (Prio %u)",
                       (unsigned int)owner_id, (unsigned int)owner_priority);
            break;
        case MUTEX_DELETED:
            MUTEX_LOGF("Mutex Status: DELETED");
            break;
        default:
            MUTEX_LOGF("Mutex Status: UNKNOWN");
    }

// Separate Schleife für die wartenden Tasks
    Mutex_WaitingTask_t* current = mutex->waiting_task;
    while (current != NULL) {
        SEGGER_SYSVIEW_PrintfHost(" -> Waiting Task: Task %u (Prio %u)",
                                  current->task->u8TaskId, current->task->u8TaskPrio);
        current = current->next;
    }
}

void delete_mutex(Mutex_t* mutex) {
    MUTEX_LOGF("Deleting mutex");

    // 1. free the waiting tasks
    Mutex_WaitingTask_t* current = mutex->waiting_task;
    while (current != NULL) {
        Mutex_WaitingTask_t* next = current->next;
        free(current);
        current = next;
    }

    // 2. set the mutex to deleted state
    mutex->status = MUTEX_DELETED;
    mutex->owner = NULL; // clear the owner
    mutex->waiting_task = NULL; // clear the waiting task list

    MUTEX_LOGF("Mutex deleted successfully");
}
