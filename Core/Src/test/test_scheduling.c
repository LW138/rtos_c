/*
 * Scheduling Test
 *
 * There are two types of scheduling tests:
 * 1. Priority Scheduling Test: Tests the scheduling behavior with custom priorities for three CPU-bound tasks.
 * 2. Idle Scheduling Test: Tests the idle task and a task that will be blocked for a longer time.
 *
 * The priority scheduling test can be used to verify the scheduling behavior with custom priorities.
 * It allows you to configure the priorities of three CPU-bound tasks and observe how the scheduler handles preemption and task switching.
 * The scheduling order can be controlled by analyzing the SystemView logs. To demonstrate that context switching works correctly, the tasks compute Fibonacci workloads in a loop.
 *
 *
 * The idle scheduling test is designed to test the idle task and a task that will be blocked for a longer time.
 * This test allows you to observe how the idle task behaves when there are no other tasks ready to run.
 * The blocked task simulates a long blocking operation, allowing you to see how the scheduler handles task blocking and context switching.
 *
 * How to use
 *
 * 1. Call `init_scheduling_test(prio1, prio2, prio3)` with desired priorities for the three tasks or just 'init_scheduling_idle()'
 * 2. Observe the task switching and execution order in SystemView.
 * 3. In case of scheduling: Check for the output of the fibonacci calculations in the SystemView logs to verify that the tasks are running as expected.
 * 4. In case of idle scheduling: Observe the idle task and the blocked task in SystemView.
 */

#include "test/test_scheduling.h"
#include "tasks/task_manager.h"


void init_scheduling_test(uint8_t prio1, uint8_t prio2, uint8_t prio3) {
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing Scheduling Test Tasks");
    // create idle task
    task_create(&idle_task, idle, 0, 10, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING); // Set idle task to ready state

    // create three worker tasks with user-provided priorities
    task_create(&task_list[0],  task1, 1, prio1, 200, NULL);
    change_task_state(&task_list[0], TASK_READY, NO_BLOCKING);

    task_create(&task_list[1], task2, 2, prio2, 200, NULL);
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING);

    task_create(&task_list[2], task3, 3, prio3, 200, NULL);
    change_task_state(&task_list[2], TASK_READY, NO_BLOCKING);
}


void init_idle_scheduling_test(void) {
    SEGGER_SYSVIEW_PrintfHost("Initializing Idle Scheduling Test Tasks");

    // create idle task
    task_create(&idle_task, idle, 0, 10, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING);

    task_create(&task_list[1], task_that_will_be_blocked, 1, 3, 200, NULL);
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING);
}


void task_that_will_be_blocked(void *args) {
    (void)args; // avoid unused parameter warning
    int delay_count = 0;

    while (1) {
        delay_count++;
        SEGGER_SYSVIEW_PrintfHost("Blocked Task: Before blocking delay, count = %d", delay_count);
        HAL_Delay(500);
        // Task is blocked for a longer time
        delay_non_blocking(get_current_task(), 2000);

        SEGGER_SYSVIEW_PrintfHost("Blocked Task: After blocking delay, count = %d", delay_count);

    }
}







// Fibonacci workload to consume CPU cycles without recursion (safe stack usage)
static uint32_t fib_iter(uint32_t n) {
    uint32_t a = 0, b = 1;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t t = a + b;
        a = b;
        b = t;
        HAL_Delay(150);
    }
    return a; // F(n)
}







// Dummy worker tasks now compute Fibonacci workloads
void task1(void *args) {
    (void)args;
    while (1) {
        uint32_t acc = 0;
        acc = fib_iter(32u);
        SEGGER_SYSVIEW_PrintfHost("Task1 workload done, acc=%lu", acc);
        HAL_Delay(100);
    }
}

void task2(void *args) {
    (void)args;
    while (1) {
        uint32_t acc = 0;
        acc = fib_iter(34u);
        SEGGER_SYSVIEW_PrintfHost("Task2 workload done, acc=%lu", acc);
        HAL_Delay(100);
    }
}

void task3(void *args) {
    (void)args;
    while (1) {
        uint32_t acc = 0;
        acc = fib_iter(36u);
        SEGGER_SYSVIEW_PrintfHost("Task3 workload done, acc=%lu", acc);
        HAL_Delay(100);
    }
}
