//
// Created by luca on 09.08.25.
//

#include "test/tests.h"
#define MESSAGE_QUEUE_SEND 90

MessageQueue_t message_queue;
uint8_t message_queue_buffer[10 * sizeof(uint32_t)];

Mutex_t shared_mutex;
uint32_t shared_resource = 0;
uint32_t task_counters[4] = {0}; // Zähler für jeden Task

Semaphore_t button_sem;

void idle(void *args){
    int count = 0;
    while (1) {
        // Idle task does nothing, just waits for context switch
        count++;
        if (count == 5) {
            count = 0;
            //     context_switch();
        }
    }
}

/*
 *
 *   Example Task Tests
 *
 */
void example_task(void *args) {
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("11111");
        HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
        HAL_Delay(100);

    }
}

void example_task2(void *args) {
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("22222");
        HAL_GPIO_TogglePin(LED3_WIFI__LED4_BLE_GPIO_Port, LED3_WIFI__LED4_BLE_Pin);
        HAL_Delay(500);
        delay_blocking(500);
    }
}

void example_task3(void *args) {
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("33333");
        HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
        HAL_Delay(500);
        delay_non_blocking(get_current_task(), 2000);
    }
}

/*
 *
 *  Message Queue Test Functions
 *
 */
void message_queue_receiver_test(void *args) {
    int value = 0;
    while (1) {
        for (;;) {
            if (receive_from_message_queue(&message_queue, &value, sizeof(value)) == 0) {
                SEGGER_SYSVIEW_PrintfHost("Consumer: empfangen %d\n", value);
            } else {
                SEGGER_SYSVIEW_PrintfHost("Consumer: Keine Nachricht in der Queue\n");
            }
            HAL_Delay(1000);  // 1000 ms warten
        } // Simuliere Wartezeit für das Senden

    }
}


void message_queue_sender_test(void *args) {
    int value = 0;
    while (1) {
        for (;;) {
            if (send_to_message_queue(&message_queue, &value, sizeof(value)) == 0) {
                SEGGER_SYSVIEW_PrintfHost("Producer: gesendet %d\n", value);
                SEGGER_SYSVIEW_RecordVoid(MESSAGE_QUEUE_SEND);
            } else {
                SEGGER_SYSVIEW_PrintfHost("Producer: Queue voll, konnte %d nicht senden\n", value);
            }
            value++;
            HAL_Delay(300);  // 1000 ms warten
        }// Simuliere Wartezeit für das Empfangen
    }
}




/*
 *
 *  Priority Based Scheduling Tests
 *
 */
void high_priority_task(void *args) {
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

// Task mit mittlerer Priorität
void medium_priority_task(void *args) {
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

// Task mit niedriger Priorität
void low_priority_task(void *args) {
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




/*
 *
 * Tests for Semaphore
 *
 */

void init_button_semaphore(void) {
    create_semaphore(&button_sem);
    take_semaphore(&button_sem);
}

void semaphore_test1(void *args) {
    while (1) {
        Semaphore_AccessStatus_t status = acquire_semaphore_blocking(&button_sem, current_task);

        if (status == SEMAPHORE_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("In LED-Blink-Task, Semaphore erworben\r\n");
            for (int i = 0; i < 5; i++)
            {
                HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
                HAL_Delay(200);
            }

            //take_semaphore(&button_sem);
        }else {
            scheduler_tick();
        }
    }
}

void semaphore_test2(void *args) {
    while (1) {
        Semaphore_AccessStatus_t status = acquire_semaphore_blocking(&button_sem, current_task);

        if (status == SEMAPHORE_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("In LED-Blink-Task 2, Semaphore erworben\r\n");
            for (int i = 0; i < 20; i++)
            {
                HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
                HAL_Delay(100);
            }

            //take_semaphore(&button_sem);
        } else {
            scheduler_tick();
        }
    }
}


/*
 *
 * Mic Test
 *
 */
void mic_task(void *args) {
    while (1) {
        // Hier könnte Code für die Mikrofonverarbeitung stehen
        SEGGER_SYSVIEW_PrintfHost("Mikrofon Task läuft");

        while(1){

        }
    }
}


/*
 *
 * Idle Test -> Validate with System View
 *
 */
void task_that_will_be_blocked(void *args) {
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("Task that will be blocked is running");
        for (int i = 0; i < 20; i++) {
            HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
            HAL_Delay(100);
        }
        // Blockiere den Task, um zu testen, ob der Scheduler korrekt wechselt
        change_task_state(get_current_task(), TASK_BLOCKED, NO_BLOCKING);
    }
}