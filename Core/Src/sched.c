//
// Created by luca on 05.05.25.
//
#include "sched.h"
#include "task.h"
#include "main.h"
#include <stddef.h>
#include "dispatcher.h"


/*
 * 1. Sched_init: init -> dann scheduler tick
 * 2. Timer aufsetzen -> alle 1sek
 * 3. ISR wird durch Timer ausgelöst
 * 4. ISR ruft scheduler_tick auf
 * 5. scheduler_tick ruft scheduler_select_next_task auf um den nächsten Task auszuwählen -> next_task wird neugesetzt
 * 6. context_switch() wird aufgerufen
 *
 */

void sched_init(void) {
    // This is the first context switch:
    context_switch();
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


