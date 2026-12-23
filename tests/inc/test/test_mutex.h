/**
 * @file    test/test_mutex.h
 * @brief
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


#ifndef RTOS_TEST_MUTEX_H
#define RTOS_TEST_MUTEX_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "SEGGER_SYSVIEW.h"
#include "tasks/task.h"
#include "sync/mutex.h"
#include "scheduling/sched.h"

// Shared state for mutex tests
/**< Global mutex used across test tasks. */
extern Mutex_t shared_mutex;
/**< Shared counter modified inside critical sections. */
extern uint32_t shared_resource;
/**< Per-task usage counters (index by task id). */
extern uint32_t task_counters[4];

/**
 * @brief Test task 1 exercising mutex lock/unlock and critical section.
 * @param args Unused
 */
void mutex_test1(void *args);
/**
 * @brief Test task 2 exercising mutex lock/unlock and critical section.
 * @param args Unused
 */
void mutex_test2(void *args);
/**
 * @brief Test task 3 exercising mutex lock/unlock and critical section.
 * @param args Unused
 */
void mutex_test3(void *args);

/**
 * @brief Initializes the mutex test: creates shared mutex and test tasks.
 */
void init_mutex_test(void);

#endif //RTOS_TEST_MUTEX_H
