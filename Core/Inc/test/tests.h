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
void idle(void *args);

// basic example task test
void example_task(void *args);
void example_task2(void *args);
void example_task3(void *args);


// message queue tests function and variables // 10 Nachrichten, jede 4 Byte groß
void message_queue_receiver_test(void *args);
void message_queue_sender_test(void *args);

// priority based scheduling tests
void medium_priority_task(void *args);
void high_priority_task(void *args);
void low_priority_task(void *args);


// idle scheduling test
void task_that_will_be_blocked(void *args);

// semaphore tests
void init_button_semaphore(void);
void semaphore_test1(void *args);
void semaphore_test2(void *args);


// microphone task
void mic_task(void *args);
#endif //RTOS_TESTS_H
