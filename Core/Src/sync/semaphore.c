#include "sync/semaphore.h"
#include <stdlib.h>
#include <stdio.h>
#include "cmsis_gcc.h" // Für __disable_irq, __enable_irq
#include "SEGGER_SYSVIEW.h"

void create_semaphore(Semaphore_t* sem) {
    sem->status = SEMAPHORE_AVAILABLE;
    sem->waiting_task = NULL;
}

void take_semaphore(Semaphore_t* sem) {
    __disable_irq();
    SEGGER_SYSVIEW_PrintfHost(">>>take_semaphore");
    if (sem->status == SEMAPHORE_DELETED) {
        __enable_irq();
        return;
    }
    sem->status = SEMAPHORE_TAKEN;
    __enable_irq();
}

void delete_semaphore(Semaphore_t* sem) {
    __disable_irq();
    Semaphore_WaitingTask_t* current = sem->waiting_task;
    while (current != NULL) {
        Semaphore_WaitingTask_t* next = current->next;
        free(current);
        current = next;
    }
    sem->status = SEMAPHORE_DELETED;
    sem->waiting_task = NULL;
    __enable_irq();
}

Semaphore_AccessStatus_t acquire_semaphore_blocking(Semaphore_t* sem, TCB_t* requesting_task) {
    __disable_irq();

    if (sem->status == SEMAPHORE_DELETED) {
        __enable_irq();
        return SEMAPHORE_ERROR;
    }

    if (sem->status == SEMAPHORE_AVAILABLE) {
        __enable_irq();
        return SEMAPHORE_ACCESS_GRANTED;
    }
    // check if the requesting task is already in the waiting list
    Semaphore_WaitingTask_t* current_task = sem->waiting_task;
    while (current_task != NULL) {
        if (current_task->task == requesting_task) {
            __enable_irq();
            change_task_state(requesting_task, TASK_BLOCKED, BLOCK_FOR_SEMAPHORE_WAITING);
            //requesting_task->state = TASK_BLOCKED;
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

        while (current != NULL && current->task->priority <= requesting_task->priority) {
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
    change_task_state(requesting_task, TASK_BLOCKED, BLOCK_FOR_SEMAPHORE_WAITING);
   // requesting_task->state = TASK_BLOCKED;

    __enable_irq();
    return SEMAPHORE_WAITING;
}

Semaphore_AccessStatus_t acquire_semaphore_non_blocking(Semaphore_t* sem, TCB_t* requesting_task) {
    __disable_irq();

    if (sem->status == SEMAPHORE_DELETED) {
        __enable_irq();
        return SEMAPHORE_ERROR;
    }

    if (sem->status == SEMAPHORE_AVAILABLE) {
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

        while (current != NULL && current->task->priority <= requesting_task->priority) {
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

    __enable_irq();
    return SEMAPHORE_WAITING;
}

Semaphore_AccessStatus_t release_semaphore(Semaphore_t* sem) {
    __disable_irq();

    SEGGER_SYSVIEW_PrintfHost(">>>release_semaphore");

    if (sem->status == SEMAPHORE_DELETED) {
        __enable_irq();
        return SEMAPHORE_ERROR;
    }

    if (sem->waiting_task != NULL) {
        // Ersten wartenden Task freigeben
        Semaphore_WaitingTask_t* waking_task = sem->waiting_task;
        sem->waiting_task = waking_task->next;
        change_task_state(waking_task->task, TASK_READY, NO_BLOCKING); // Setze den Zustand des wartenden Tasks auf bereit
       // waking_task->task->state = TASK_READY;
        free(waking_task);
        sem->status = SEMAPHORE_AVAILABLE;
        __enable_irq();
        return SEMAPHORE_ACCESS_GRANTED;
    } else {
        // Kein Task wartet, Semaphore freigeben
        sem->status = SEMAPHORE_AVAILABLE;
        __enable_irq();
        return SEMAPHORE_ACCESS_GRANTED;
    }
}

void flush_semaphore(Semaphore_t* sem) {
    __disable_irq();
    SEGGER_SYSVIEW_PrintfHost(">>>flush_semaphore");

    Semaphore_WaitingTask_t* current = sem->waiting_task;
    while (current != NULL) {
        Semaphore_WaitingTask_t* next = current->next;
        change_task_state(current->task, TASK_READY, NO_BLOCKING); // Setze den Zustand des wartenden Tasks auf bereit
        //current->task->state = TASK_READY;
        free(current);
        current = next;
    }
    sem->waiting_task = NULL;
    sem->status = SEMAPHORE_AVAILABLE;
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
            printf("Task %d (Prio %d) ", current->task->task_id, current->task->priority);
            current = current->next;
            if (current != NULL) {
                printf("-> ");
            }
        }
        printf("\n");
    }
}
