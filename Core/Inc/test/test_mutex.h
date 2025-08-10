//
// Created by luca on 10.08.25.
//

#ifndef RTOS_TEST_MUTEX_H
#define RTOS_TEST_MUTEX_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "SEGGER_SYSVIEW.h"
#include "tasks/task.h"
#include "sync/mutex.h"
#include "scheduling/sched.h"
#include "test/tests.h"

// Globale Variablen für Mutex-Tests
extern Mutex_t shared_mutex;
extern uint32_t shared_resource;
extern uint32_t task_counters[4];

// Mutex-Test-Funktionen
void mutex_test1(void *args);
void mutex_test2(void *args);
void mutex_test3(void *args);

// Initialisierungsfunktion
void init_mutex_test(void);

#endif //RTOS_TEST_MUTEX_H
