/**
 * @file test/test_delay.h
 * @brief Blocking and non-blocking delay test tasks and initializer.
 *
 * In the SystemView Logs you can see the blocking and non-blocking delays in action.
 *
 * Note: if non-blocking delays are used, in can happend that the delay is longer than requested, because the task
 * has to be scheduled again after delay is over
 */

#ifndef RTOS_TEST_DELAY_H
#define RTOS_TEST_DELAY_H

#include "stm32l4xx_hal.h"
#include "SEGGER_SYSVIEW.h"
#include "scheduling/sched.h"
#include "tasks/task_manager.h"
#include "sync/delay.h"
#include "tasks/task.h"

/**
 * @brief Initializes the delay test (idle + blocking/non-blocking tasks).
 */
void init_delay_test(void);

/**
 * @brief Task that exercises the non-blocking delay using soft timers.
 * @param args Unused
 */
void test_non_blocking(void *args);

/**
 * @brief Task that exercises the blocking busy-wait delay.
 * @param args Unused
 */
void test_blocking(void *args);

#endif //RTOS_TEST_DELAY_H
