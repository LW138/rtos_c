/**
 * @file    test_scheduling.h
 * @brief   Scheduling test definitions and task prototypes.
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

#endif //RTOS_SCHEDULING_H
