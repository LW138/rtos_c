/**
 * @file    test/test_semaphore.h
 * @brief
 *
 * Semaphore Test
 *
 * This test verifies the correct operation of the binary semaphore implementation in the RTOS.
 * It covers the following aspects:
 *  - Semaphore initialization and acquisition
 *  - Task synchronization using a shared semaphore (button_sem)
 *  - Blocking and waking tasks based on semaphore availability
 *  - Resource protection and mutual exclusion
 *
 * The test creates two tasks with equal priorities and an idle task. The semaphore is initialized and immediately taken,
 * simulating a locked state. The tasks attempt to acquire the semaphore in a blocking manner. When the semaphore is released
 * (due to blue user button press), the tasks can aquire it and toggle their LEDs.
 *
 * How to run:
 * 1. Call `init_semaphore_test()` during system initialization.
 * 2. Press the blue user button to release the semaphore and allow tasks to run.
 * 3. Observe the LED toggling behavior on the board and the logs in SystemView.
 */



#ifndef RTOS_TEST_SEMAPHORE_H
#define RTOS_TEST_SEMAPHORE_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "SEGGER_SYSVIEW.h"
#include "tasks/task.h"
#include "sync/delay.h"
#include "sync/semaphore.h"
#include "tasks/task_manager.h"
#include "tasks/task.h"
#include "scheduling/sched.h"
#include "sync/delay.h"
#include "main.h"



/**
 * @brief Initializes the semaphore test (idle + two test tasks).
 */
void init_semaphore_test(void);

/**
 * @brief Initializes the button semaphore used to synchronize tasks.
 */
void init_button_semaphore(void);

/**
 * @brief Semaphore test task 1: acquires semaphore and performs work.
 * @param args Unused
 */
void semaphore_test1(void *args);

/**
 * @brief Semaphore test task 2: acquires semaphore and performs work.
 * @param args Unused
 */
void semaphore_test2(void *args);

#endif //RTOS_TEST_SEMAPHORE_H
