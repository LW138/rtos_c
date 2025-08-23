/**
 * @file    test_scheduling.h
 * @brief
 *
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

#ifndef RTOS_SCHEDULING_H
#define RTOS_SCHEDULING_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "SEGGER_SYSVIEW.h"
#include "tasks/task.h"
#include "sync/delay.h"
#include "scheduling/sched.h"
#include "sync/delay.h"
#include "main.h"



/**
 * @brief Worker task 1 used in the priority scheduling test.
 * @param args Unused
 */
void task1(void *args);

/**
 * @brief Worker task 2 used in the priority scheduling test.
 * @param args Unused
 */
void task2(void *args);

/**
 * @brief Worker task 3 used in the priority scheduling test.
 * @param args Unused
 */
void task3(void *args);

/**
 * @brief Initializes the priority scheduling test.
 * @param prio1 Priority for task1 (lower value = higher priority)
 * @param prio2 Priority for task2 (lower value = higher priority)
 * @param prio3 Priority for task3 (lower value = higher priority)
 */
void init_scheduling_test(uint8_t prio1, uint8_t prio2, uint8_t prio3);

/**
 * @brief Task that deliberately blocks to demonstrate idle scheduling.
 * @param args Unused
 */
void task_that_will_be_blocked(void *args);

/**
 * @brief Initializes the idle scheduling test (idle + two demo tasks).
 */
void init_idle_scheduling_test(void);

/**
 * @brief Tests dynamic priority changes at runtime.
 */
void init_dynamic_priority_test(void);

/**
 * @brief Demo task for dynamic priority testing.
 * @param args Unused
 */
void priority_change_demo_task(void *args);

#endif //RTOS_SCHEDULING_H
