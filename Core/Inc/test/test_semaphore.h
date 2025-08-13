/**
 * @file    test_semaphore.h
 * @brief   Semaphore test definitions and task prototypes.
 */

//
// Created by luca on 10.08.25.
//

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
