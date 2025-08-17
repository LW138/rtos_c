/**
* @file    semaphore.c
 * @brief   Binary semaphore implementation for RTOS
 * @ingroup Semaphore
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

#include "sync/semaphore.h"
#include <stdlib.h>
#include <stdio.h>
#include "cmsis_gcc.h" // Für __disable_irq, __enable_irq
#include "SEGGER_SYSVIEW.h"

void create_semaphore(Semaphore_t* sem) {
    SEMAPHORE_LOGF("Creating semaphore");
    sem->status = SEMAPHORE_AVAILABLE;
    sem->waiting_task = NULL;
}

void take_semaphore(Semaphore_t* sem) {
    __disable_irq();
    SEMAPHORE_LOGF("Taking semaphore");
    if (sem->status == SEMAPHORE_DELETED) {
        SEMAPHORE_LOGF("Take failed - semaphore deleted");
        __enable_irq();
        return;
    }
    sem->status = SEMAPHORE_TAKEN;
    SEMAPHORE_LOGF("Semaphore taken successfully");
    __enable_irq();
}

void delete_semaphore(Semaphore_t* sem) {
    SEMAPHORE_LOGF("Deleting semaphore");
    __disable_irq();
    Semaphore_WaitingTask_t* current = sem->waiting_task;
    while (current != NULL) {
        Semaphore_WaitingTask_t* next = current->next;
        free(current);
        current = next;
    }
    sem->status = SEMAPHORE_DELETED;
    sem->waiting_task = NULL;
    SEMAPHORE_LOGF("Semaphore deleted successfully");
    __enable_irq();
}

Semaphore_AccessStatus_t acquire_semaphore_blocking(Semaphore_t* sem, TCB_sctTCB_t* requesting_task) {
    SEMAPHORE_LOGF("Task %u requests blocking acquire for semaphore", (unsigned int) requesting_task->u8TaskId);
    __disable_irq();

    if (sem->status == SEMAPHORE_DELETED) {
        SEMAPHORE_LOGF("Blocking acquire failed - semaphore deleted");
        __enable_irq();
        return SEMAPHORE_ERROR;
    }

    if (sem->status == SEMAPHORE_AVAILABLE) {
        SEMAPHORE_LOGF("Semaphore available - granted to task %u", (unsigned int) requesting_task->u8TaskId);
        __enable_irq();
        return SEMAPHORE_ACCESS_GRANTED;
    }
    // check if the requesting task is already in the waiting list
    Semaphore_WaitingTask_t* current_task = sem->waiting_task;
    while (current_task != NULL) {
        if (current_task->task == requesting_task) {
            __enable_irq();
            change_task_state(requesting_task, TaskState_Blocked, BLOCK_FOR_SEMAPHORE_WAITING);
            //requesting_task->state = TaskState_Blocked;
            return SEMAPHORE_WAITING;
        }
        current_task = current_task->next;
    }

    Semaphore_WaitingTask_t* new_waiting_task = malloc(sizeof(Semaphore_WaitingTask_t));
    if (!new_waiting_task) {
        __enable_irq();
        return SEMAPHORE_ERROR;
    }
    new_waiting_task->task = requesting_task;
    new_waiting_task->next = NULL;

    if (sem->waiting_task == NULL) {
        sem->waiting_task = new_waiting_task;
    } else {
        Semaphore_WaitingTask_t* current = sem->waiting_task;
        Semaphore_WaitingTask_t* previous = NULL;

        while (current != NULL && current->task->u8TaskPrio <= requesting_task->u8TaskPrio) {
            previous = current;
            current = current->next;
        }

        if (previous == NULL) {
            new_waiting_task->next = sem->waiting_task;
            sem->waiting_task = new_waiting_task;
        } else {
            new_waiting_task->next = current;
            previous->next = new_waiting_task;
        }
    }

    change_task_state(requesting_task, TaskState_Blocked, BLOCK_FOR_SEMAPHORE_WAITING);


    __enable_irq();
    return SEMAPHORE_WAITING;
}

Semaphore_AccessStatus_t acquire_semaphore_non_blocking(Semaphore_t* sem, TCB_sctTCB_t* requesting_task) {
    SEMAPHORE_LOGF("Task %u requests non-blocking acquire for semaphore", (unsigned int) requesting_task->u8TaskId);
    __disable_irq();

    if (sem->status == SEMAPHORE_DELETED) {
        SEMAPHORE_LOGF("Non-blocking acquire failed - semaphore deleted");
        __enable_irq();
        return SEMAPHORE_ERROR;
    }

    if (sem->status == SEMAPHORE_AVAILABLE) {
        SEMAPHORE_LOGF("Non-blocking acquire granted to task %u", (unsigned int) requesting_task->u8TaskId);
        __enable_irq();
        return SEMAPHORE_ACCESS_GRANTED;
    }
    // check if the requesting task is already in the waiting list
    Semaphore_WaitingTask_t* current_task = sem->waiting_task;
    while (current_task != NULL) {
        if (current_task->task == requesting_task) {
            __enable_irq();
            return SEMAPHORE_WAITING;
        }
        current_task = current_task->next;
    }

    Semaphore_WaitingTask_t* new_waiting_task = malloc(sizeof(Semaphore_WaitingTask_t));
    if (!new_waiting_task) {
        __enable_irq();
        return SEMAPHORE_ERROR;
    }
    new_waiting_task->task = requesting_task;
    new_waiting_task->next = NULL;

    if (sem->waiting_task == NULL) {
        sem->waiting_task = new_waiting_task;
    } else {
        Semaphore_WaitingTask_t* current = sem->waiting_task;
        Semaphore_WaitingTask_t* previous = NULL;

        while (current != NULL && current->task->u8TaskPrio <= requesting_task->u8TaskPrio) {
            previous = current;
            current = current->next;
        }

        if (previous == NULL) {
            new_waiting_task->next = sem->waiting_task;
            sem->waiting_task = new_waiting_task;
        } else {
            new_waiting_task->next = current;
            previous->next = new_waiting_task;
        }
    }

    SEMAPHORE_LOGF("Non-blocking acquire failed - semaphore busy");
    __enable_irq();
    return SEMAPHORE_WAITING;
}

Semaphore_AccessStatus_t release_semaphore(Semaphore_t* sem) {
    if (sem->status == SEMAPHORE_DELETED) {
        SEMAPHORE_LOGF("Release failed - semaphore deleted");
        return SEMAPHORE_ERROR;
    }

    if (sem->status == SEMAPHORE_AVAILABLE) {
        return SEMAPHORE_ACCESS_GRANTED;
    }


    SEMAPHORE_LOGF("Releasing semaphore");
    __disable_irq();

    if (sem->status == SEMAPHORE_DELETED) {
        SEMAPHORE_LOGF("Release failed - semaphore deleted");
        __enable_irq();
        return SEMAPHORE_ERROR;
    }

    if (sem->waiting_task != NULL) {
        // Ersten wartenden Task freigeben
        Semaphore_WaitingTask_t* waking_task = sem->waiting_task;
        SEMAPHORE_LOGF("Waking task %u", (unsigned int) waking_task->task->u8TaskId);
        sem->waiting_task = waking_task->next;
        change_task_state(waking_task->task, TaskState_Ready, NO_BLOCKING);
        free(waking_task);
        sem->status = SEMAPHORE_AVAILABLE;
        __enable_irq();
        return SEMAPHORE_ACCESS_GRANTED;
    } else {
        SEMAPHORE_LOGF("Semaphore released - no waiting tasks");
        sem->status = SEMAPHORE_AVAILABLE;
        __enable_irq();
        return SEMAPHORE_ACCESS_GRANTED;
    }
}

void flush_semaphore(Semaphore_t* sem) {
    SEMAPHORE_LOGF("Flushing semaphore");
    __disable_irq();

    Semaphore_WaitingTask_t* current = sem->waiting_task;
    while (current != NULL) {
        Semaphore_WaitingTask_t* next = current->next;
        change_task_state(current->task, TaskState_Ready, NO_BLOCKING);
        free(current);
        current = next;
    }
    sem->waiting_task = NULL;
    sem->status = SEMAPHORE_AVAILABLE;
    SEMAPHORE_LOGF("All waiting tasks flushed");
    __enable_irq();
}

void info_semaphore(Semaphore_t* sem) {
    if (sem == NULL) {
        printf("Semaphore is NULL\n");
        return;
    }
    printf("Semaphore Status: %d\n", sem->status);
    printf("Waiting Tasks: ");
    Semaphore_WaitingTask_t* current = sem->waiting_task;
    if (current == NULL) {
        printf("None\n");
    } else {
        while (current != NULL) {
            printf("Task %d (Prio %d) ", current->task->u8TaskId, current->task->u8TaskPrio);
            current = current->next;
            if (current != NULL) {
                printf("-> ");
            }
        }
        printf("\n");
    }
}
