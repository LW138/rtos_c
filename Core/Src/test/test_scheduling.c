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


void set_task_priority(uint8_t priority) {
    // Set the priority of the current task to the given priority
    TCB_t* task = get_current_task();
    task->priority = priority;
    SEGGER_SYSVIEW_PrintfHost("Scheduling Test: Task %u priority changed to %u", (unsigned int)task->task_id, priority);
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

