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
#include "test/tests.h"
#include "sync/semaphore.h"

void init_semaphore_test(void *args);
void init_button_semaphore(void);
void semaphore_test1(void *args);
void semaphore_test2(void *args);

#endif //RTOS_TEST_SEMAPHORE_H
