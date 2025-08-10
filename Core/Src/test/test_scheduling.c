//
// Created by luca on 10.08.25.
//

#include "test/test_scheduling.h"
#include "tasks/task_manager.h"

uint8_t low_initial_priority = 6;
uint8_t medium_initial_priority = 4;
uint8_t high_initial_priority = 2;

void init_scheduling_test(void) {
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing Message Queue Test Tasks");
    //create idle task
    task_create(&idle_task, idle, 0, 10, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING); // Set idle task to ready state

    // create the first task
    task_create(&task_list[0],  low_priority_task, 1, low_initial_priority, 200, NULL);
    change_task_state(&task_list[0], TASK_READY, NO_BLOCKING); // Set first task to ready state

    // create the second task
    task_create(&task_list[1], medium_priority_task, 2, medium_initial_priority, 200, NULL);
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING); // Set second task to ready state

    // create the second task
    task_create(&task_list[2], high_priority_task, 3, high_initial_priority, 200, NULL);
    change_task_state(&task_list[2], TASK_READY, NO_BLOCKING); // Set second task to ready state

}

void init_idle_scheduling_test(void) {
    SEGGER_SYSVIEW_PrintfHost("Initializing Idle Scheduling Test Tasks");

    // Idle Task erstellen
    task_create(&idle_task, idle, 0, 10, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING);

    // Idle Scheduling Test Tasks erstellen
    task_create(&task_list[0], init_scheduling_idle_test, 1, 5, 200, NULL);
    change_task_state(&task_list[0], TASK_READY, NO_BLOCKING);

    task_create(&task_list[1], task_that_will_be_blocked, 2, 3, 200, NULL);
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING);
}


void set_task_priority(uint8_t priority) {
    // Set the priority of the current task to the given priority
    TCB_t* task = get_current_task();
    task->priority = priority;
    SEGGER_SYSVIEW_PrintfHost("Scheduling Test: Task %u priority changed to %u", (unsigned int)task->task_id, priority);
}

void init_scheduling_idle_test(void *args) {
    (void)args; // Vermeidet Warnung über unbenutzte Parameter
    int counter = 0;

    while (1) {
        counter++;
        SEGGER_SYSVIEW_PrintfHost("Idle Test: Task läuft, Counter = %d", counter);

        if (counter % 10 == 0) {
            SEGGER_SYSVIEW_PrintfHost("Idle Test: Triggering scheduler tick");
            scheduler_tick();
        }

        HAL_Delay(500);
    }
}

void task_that_will_be_blocked(void *args) {
    (void)args; // Vermeidet Warnung über unbenutzte Parameter
    int delay_count = 0;

    while (1) {
        delay_count++;
        SEGGER_SYSVIEW_PrintfHost("Blocked Task: Vor Blocking-Delay, Count = %d", delay_count);

        // Task wird für längere Zeit blockiert
        delay_blocking(2000);

        SEGGER_SYSVIEW_PrintfHost("Blocked Task: Nach Blocking-Delay, Count = %d", delay_count);

        HAL_Delay(1000);
    }
}


void low_priority_task(void *args) {
    int counter = 0;
    int priority_changed = 0;
    while (1) {
        if (priority_changed) {
            set_task_priority(low_initial_priority);
            priority_changed = 0;
            scheduler_tick();
        } else {
            counter++;
            if (counter == 5) {
                set_task_priority(15); // temporär höchste Priorität
                counter = 0;
                priority_changed = 1;
                scheduler_tick();
            }
        }
        HAL_Delay(100);
    }
}

void medium_priority_task(void *args) {
    int counter = 0;
    int priority_changed = 0;
    while (1) {


        if (priority_changed) {
            set_task_priority(medium_initial_priority);
            priority_changed = 0;
            scheduler_tick();
        } else {
            counter++;
            if (counter == 5) {
                set_task_priority(15);
                counter = 0;
                priority_changed = 1;
                scheduler_tick();
            }
        }
        HAL_Delay(100);
    }
}

void high_priority_task(void *args) {
    int counter = 0;
    int priority_changed = 0;
    while (1) {

        if (priority_changed) {
            set_task_priority(high_initial_priority);
            priority_changed = 0;
            scheduler_tick();
        } else {
            counter++;
            if (counter == 5) {
                set_task_priority(15);
                counter = 0;
                priority_changed = 1;
                scheduler_tick();
            }
        }
        HAL_Delay(100);
    }
}
