#include "test/test_scheduling.h"
#include "tasks/task_manager.h"


void init_scheduling_test(uint8_t prio1, uint8_t prio2, uint8_t prio3) {
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing Scheduling Test Tasks");
    // create idle task
    task_create(&idle_task, idle, IDLE_TASK_ID, 15, "IDLE", NULL);

    // create three worker tasks with user-provided priorities
    task_create(&task_list[0],  task1, 1, prio1, "Prio 1 Task", NULL);
    change_task_state(&task_list[0], TaskState_Ready, NO_BLOCKING);

    task_create(&task_list[1], task2, 2, prio2, "Prio 2 Task",NULL);
    change_task_state(&task_list[1], TaskState_Ready, NO_BLOCKING);

    task_create(&task_list[2], task3, 3, prio3, "Prio 3 Task",NULL);
    change_task_state(&task_list[2], TaskState_Ready, NO_BLOCKING);
}


void init_idle_scheduling_test(void) {
    SEGGER_SYSVIEW_PrintfHost("Initializing Idle Scheduling Test Tasks");

    // create idle task
    task_create(&idle_task, idle, IDLE_TASK_ID, 15, "IDLE", NULL);

    task_create(&task_list[1], task_that_will_be_blocked, 1, 3, "Task", NULL);
    change_task_state(&task_list[1], TaskState_Ready, NO_BLOCKING);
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

void init_dynamic_priority_test(void) {
    SEGGER_SYSVIEW_PrintfHost("Initializing Dynamic Priority Test");

    // create idle task
    task_create(&idle_task, idle, IDLE_TASK_ID, 15, "IDLE", NULL);

    // create a task that will demonstrate dynamic priority changes
    task_create(&task_list[0], priority_change_demo_task, 1, 5, "Priority Demo", NULL);
    change_task_state(&task_list[0], TaskState_Ready, NO_BLOCKING);

    // create two additional tasks with different priorities
    task_create(&task_list[1], task2, 2, 3, "High Priority Task", NULL);
    change_task_state(&task_list[1], TaskState_Ready, NO_BLOCKING);

    task_create(&task_list[2], task3, 3, 7, "Low Priority Task", NULL);
    change_task_state(&task_list[2], TaskState_Ready, NO_BLOCKING);
}

void priority_change_demo_task(void *args) {
    (void)args;
    int cycle_count = 0;
    
    while (1) {
        cycle_count++;
        
        SEGGER_SYSVIEW_PrintfHost("Priority Demo Task: Cycle %d, Current Priority: %u", 
                                 cycle_count, get_current_task()->u8TaskPrio);
        
        // Change priority every few cycles to demonstrate dynamic behavior
        if (cycle_count % 3 == 0) {
            uint8_t new_priority = (cycle_count % 6 == 0) ? 1 : 9; // Switch between high (1) and low (9) priority
            SEGGER_SYSVIEW_PrintfHost("Priority Demo Task: Changing priority to %u", new_priority);
            task_set_priority(get_current_task(), new_priority);
        }
        
        // Do some work
        uint32_t acc = fib_iter(30u);
        SEGGER_SYSVIEW_PrintfHost("Priority Demo Task: Work done, acc=%lu", acc);
        
        HAL_Delay(200);
    }
}