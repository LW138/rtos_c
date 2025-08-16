/*
 * Mutex Test Scenario
 *
 * This test scenario is designed to evaluate the behavior and correctness of our mutex implementation.
 * The test initializes a shared mutex and creates several tasks with equal priorities.
 * The tasks repeatedly try to lock the mutex, increment the shared resource, and then unlock the mutex,
 * simulating concurrent access and ensuring mutual exclusion.


 * How to run:
 * 1. Call `init_mutex_test()` during system initialization.
 * 2. Observe the tasks in SystemView.
 * 3. The tasks will log their attempts to lock the mutex, increment the shared resource, and unlock it.
 * 4. Verify that the shared resource is incremented correctly and that no two tasks access it simultaneously.
 */

#include "test/test_mutex.h"
#include "tasks/task_manager.h"

// global variables for mutex test
Mutex_t shared_mutex;
uint32_t shared_resource = 0;
uint32_t task_counters[4] = {0}; // counter for each task to track how many times it accessed the shared resource

void init_mutex_test(void) {
    SEGGER_SYSVIEW_PrintfHost("Initializing Mutex Test Tasks");

    // init shared mutex
    create_mutex(&shared_mutex);

    // create idle task
    task_create(&idle_task, idle, IDLE_TASK_ID, 15, "IDLE", NULL);

    // create test tasks with equal priority to concurrently try to access the mutex
    task_create(&task_list[0], mutex_test1, 1, 2, "Mutex Test Task 1", NULL);
    change_task_state(&task_list[0], TaskState_Ready, NO_BLOCKING);

    task_create(&task_list[1], mutex_test2, 2, 2, "Mutex Test Task 2", NULL);
    change_task_state(&task_list[1], TaskState_Ready, NO_BLOCKING);

    task_create(&task_list[2], mutex_test3, 3, 2, "Mutex Test Task 3", NULL);
    change_task_state(&task_list[2], TaskState_Ready, NO_BLOCKING);
}

void mutex_test1(void *args) {
    (void)args;
    int task_id = 1;
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("Try to lock mutex");
        Mutex_AccessStatus_t status = lock_mutex_blocking(&shared_mutex, get_current_task());

        if (status == MUTEX_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("Mutex locked successfully");
            shared_resource++;
            task_counters[task_id]++;
            SEGGER_SYSVIEW_PrintfHost("Resource = %lu, task %u used resource %lu times", shared_resource, (unsigned int)task_id, task_counters[task_id]);
            info_mutex(&shared_mutex);
            HAL_Delay(2000);
            SEGGER_SYSVIEW_PrintfHost("Try to unlock mutex");
            unlock_mutex_blocking(&shared_mutex, get_current_task());
        }
    }
}

void mutex_test2(void *args) {
    (void)args;
    int task_id = 2;
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("Try to lock mutex");
        Mutex_AccessStatus_t status = lock_mutex_blocking(&shared_mutex, get_current_task());

        if (status == MUTEX_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("Mutex locked successfully");
            shared_resource++;
            task_counters[task_id]++;
            SEGGER_SYSVIEW_PrintfHost("Resource = %lu, task %u used resource %lu times", shared_resource, (unsigned int)task_id, task_counters[task_id]);
            info_mutex(&shared_mutex);
            HAL_Delay(3000);
            SEGGER_SYSVIEW_PrintfHost("Try to unlock mutex");
            unlock_mutex_blocking(&shared_mutex, get_current_task());
        }
    }
}

void mutex_test3(void *args) {
    (void)args;
    int task_id = 3;
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("Try to lock mutex", "LOW");
        Mutex_AccessStatus_t status = lock_mutex_blocking(&shared_mutex, get_current_task());

        if (status == MUTEX_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("Mutex locked successfully", "LOW");
            shared_resource++;
            task_counters[task_id]++;
            SEGGER_SYSVIEW_PrintfHost("Resource = %lu, task %u used resource %lu times" , shared_resource, (unsigned int)task_id,task_counters[task_id]);
            info_mutex(&shared_mutex);
            HAL_Delay(2000);
            SEGGER_SYSVIEW_PrintfHost("Try to unlock mutex", "LOW");
            unlock_mutex_blocking(&shared_mutex, get_current_task());
        }
    }
}
