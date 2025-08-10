//
// Created by luca on 10.08.25.
//

#include "test/test_mutex.h"
#include "tasks/task_manager.h"

// Globale Variablen für Mutex-Tests
Mutex_t shared_mutex;
uint32_t shared_resource = 0;
uint32_t task_counters[4] = {0}; // Zähler für jeden Task

void init_mutex_test(void) {
    SEGGER_SYSVIEW_PrintfHost("Initializing Mutex Test Tasks");

    // Mutex initialisieren
    create_mutex(&shared_mutex);

    // Idle Task erstellen
    task_create(&idle_task, idle, 0, 10, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING);

    // Mutex Test Tasks erstellen mit unterschiedlichen Prioritäten
    // Note: höherer Prioritätswert = niedrigere Priorität
    task_create(&task_list[0], mutex_test1, 1, 2, 200, NULL); // Hohe Priorität
    change_task_state(&task_list[0], TASK_READY, NO_BLOCKING);

    task_create(&task_list[1], mutex_test2, 2, 2, 200, NULL); // Mittlere Priorität
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING);

    task_create(&task_list[2], mutex_test3, 3, 2, 200, NULL); // Niedrige Priorität
    change_task_state(&task_list[2], TASK_READY, NO_BLOCKING);
}

void mutex_test1(void *args) {
    (void)args; // Vermeidet Warnung über unbenutzte Parameter
    int task_id = 1; // Task-ID für Zählerzuordnung
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("HIGH: Versuche Mutex zu sperren\r\n");
        Mutex_AccessStatus_t status = lock_mutex_blocking(&shared_mutex, get_current_task());

        if (status == MUTEX_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("HIGH: Mutex gesperrt\r\n");
            shared_resource++;
            task_counters[task_id]++;

            SEGGER_SYSVIEW_PrintfHost("HIGH: Ressource = %lu, Task verwendet Ressource %lu mal\r\n",
                                      shared_resource, task_counters[task_id]);

            // Mutex-Informationen anzeigen
            info_mutex(&shared_mutex);

            HAL_Delay(2000);

            // Entsperren des Mutex
            unlock_mutex_blocking(&shared_mutex, get_current_task());
            SEGGER_SYSVIEW_PrintfHost("HIGH: Mutex freigegeben\r\n");
        } else {
            SEGGER_SYSVIEW_PrintfHost("HIGH: Konnte Mutex nicht sperren, Status: %d\r\n", status);
            scheduler_tick();
        }
    }
}

void mutex_test2(void *args) {
    (void)args; // Vermeidet Warnung über unbenutzte Parameter
    int task_id = 2; // Task-ID für Zählerzuordnung
    while (1) {
        // Versuchen, den Mutex zu sperren
        SEGGER_SYSVIEW_PrintfHost("MED: Versuche Mutex zu sperren\r\n");
        Mutex_AccessStatus_t status = lock_mutex_blocking(&shared_mutex, get_current_task());

        if (status == MUTEX_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("MED: Mutex gesperrt\r\n");
            // Kritischer Abschnitt - auf gemeinsame Ressource zugreifen
            shared_resource++;
            task_counters[task_id]++;

            SEGGER_SYSVIEW_PrintfHost("MED: Ressource = %lu, Task verwendet Ressource %lu mal\r\n",
                                      shared_resource, task_counters[task_id]);

            // Mutex-Informationen anzeigen
            info_mutex(&shared_mutex);

            HAL_Delay(3000);

            // Entsperren des Mutex
            unlock_mutex_blocking(&shared_mutex, get_current_task());
            SEGGER_SYSVIEW_PrintfHost("MED: Mutex freigegeben\r\n");
        } else {
            SEGGER_SYSVIEW_PrintfHost("MED: Konnte Mutex nicht sperren, Status: %d\r\n", status);
            scheduler_tick();
        }
    }
}

void mutex_test3(void *args) {
    (void)args; // Vermeidet Warnung über unbenutzte Parameter
    int task_id = 3; // Task-ID für Zählerzuordnung
    while (1) {
        // Versuchen, den Mutex zu sperren
        SEGGER_SYSVIEW_PrintfHost("LOW: Versuche Mutex zu sperren\r\n");
        Mutex_AccessStatus_t status = lock_mutex_blocking(&shared_mutex, get_current_task());

        if (status == MUTEX_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("LOW: Mutex gesperrt\r\n");
            // Kritischer Abschnitt - auf gemeinsame Ressource zugreifen
            shared_resource++;
            task_counters[task_id]++;

            SEGGER_SYSVIEW_PrintfHost("LOW: Ressource = %lu, Task verwendet Ressource %lu mal\r\n",
                                      shared_resource, task_counters[task_id]);

            // Mutex-Informationen anzeigen
            info_mutex(&shared_mutex);

            HAL_Delay(2000);

            // Entsperren des Mutex
            unlock_mutex_blocking(&shared_mutex, get_current_task());
            SEGGER_SYSVIEW_PrintfHost("LOW: Mutex freigegeben\r\n");
        } else {
            SEGGER_SYSVIEW_PrintfHost("LOW: Konnte Mutex nicht sperren, Status: %d\r\n", status);
            scheduler_tick();
        }
    }
}
