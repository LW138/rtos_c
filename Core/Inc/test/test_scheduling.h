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

void low_priority_task(void *args);
void medium_priority_task(void *args);
void high_priority_task(void *args);
void init_scheduling_test(void);
void set_task_priority(uint8_t priority);

#endif //RTOS_SCHEDULING_H
