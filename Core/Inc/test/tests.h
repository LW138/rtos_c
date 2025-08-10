//
// Created by luca on 09.08.25.
//

#ifndef RTOS_TESTS_H
#define RTOS_TESTS_H

#include "ipc/message_queue.h"
#include "sync/mutex.h"
#include "scheduling/sched.h"
#include "sync/delay.h"
#include "sync/semaphore.h"
#include "main.h"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "SEGGER_SYSVIEW.h"


//idle


// basic example task test
void example_task(void *args);
void dummy_task2(void *args);
void dummy_task3(void *args);




// priority based scheduling test
void init_mutex_test(void *args);
void mutex_test1(void *args);
void mutex_test2(void *args);
void mutex_test3(void *args);


// idle scheduling test
void init_scheduling_idle_test(void *args);
void task_that_will_be_blocked(void *args);

// semaphore test



// microphone task
void mic_task(void *args);
#endif //RTOS_TESTS_H
