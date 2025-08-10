//
// Created by luca on 10.08.25.
//

#ifndef RTOS_SCHEDULING_H
#define RTOS_SCHEDULING_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "SEGGER_SYSVIEW.h"
#include "tasks/task.h"
#include "sync/delay.h"
#include "test/tests.h"

// Priority scheduling test functions
void low_priority_task(void *args);
void medium_priority_task(void *args);
void high_priority_task(void *args);
void init_scheduling_test(void);
void set_task_priority(uint8_t priority);

// Idle scheduling test functions
void init_scheduling_idle_test(void *args);
void task_that_will_be_blocked(void *args);
void init_idle_scheduling_test(void);

#endif //RTOS_SCHEDULING_H
