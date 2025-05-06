//
// Created by luca on 05.05.25.
//
#include "sched.h"
#include "task.h"
#include "main.h"
#include <stddef.h>


TCB_t current_task;
TCB_t next_task;

void sched_init(void) {
    current_task = task_create(NULL, 0, 0, NULL);
    init_stack(&current_task, NULL, NULL);


    next_task = task_create(NULL, 5, 5, NULL);
    init_stack(&next_task, (void (*)(void *)) &example_task, NULL);



    // Initialize the scheduler
    // This function can be used to initialize any data structures or variables needed for the scheduler
    current_task_index = 0;
    for (uint8_t i = 0; i < MAX_NUMBER_OF_TASKS; i++) {
        task_list[i].state = TASK_SUSPENDED;
    }
}

void sched_start(void) {
    // Start the scheduler
    // This function can be used to start the scheduler and begin task execution
    while (1) {
        // Wähle die nächste ausführbare Task
        TCB_t* next_task = scheduler_select_next_task();
        if (next_task != NULL && next_task->state == TASK_READY) {
            // Führe die Task aus
            next_task->task_func(NULL);
        }
    }
}


void scheduler_tick(void) {
    // This function is called on each tick interrupt
    // It can be used to manage task time slices and perform context switching
    // Diese Funktion wird bei jedem Tick-Interrupt aufgerufen
    // Hier kannst du Zeit-Slices verwalten oder Tasks blockieren/entsperren


    for (uint8_t i = 0; i < current_task_index; i++) {
        if (task_list[i].state == TASK_READY) {
            // Beispiel: Reduziere verbleibende Zeit-Slices
            // (Falls Zeit-Slice-Logik implementiert ist)
        }
    }
}

TCB_t* scheduler_select_next_task(void) {
    // Wähle die nächste ausführbare Task basierend auf Priorität oder Round-Robin
    for (uint8_t i = 0; i < current_task_index; i++) {
        if (task_list[i].state == TASK_READY) {
            return &task_list[i];
        }
    }
    return NULL; // Keine ausführbare Task gefunden
}


