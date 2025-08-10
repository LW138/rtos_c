/*
 *
 * Tests for Semaphore
 *
 */

#include "test/test_semaphore.h"

Semaphore_t button_sem;


void init_semaphore_test(void) {
    init_button_semaphore();
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing Message Queue Test Tasks");
    //create idle task
    task_create(&idle_task, idle, 0, 10, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING); // Set idle task to ready state

    // create the first task
    task_create(&task_list[0],  semaphore_test1, 1, 3, 200, NULL);
    change_task_state(&task_list[0], TASK_READY, NO_BLOCKING); // Set first task to ready state

    // create the second task
    task_create(&task_list[1], semaphore_test2, 2, 3, 200, NULL);
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING); // Set second task to ready state
}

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