//
// Created by luca on 09.08.25.
//

#ifndef RTOS_TEST_MESSAGE_QUEUE_H
#define RTOS_TEST_MESSAGE_QUEUE_H

#include "ipc/message_queue.h"
#include "sync/delay.h"
#include "main.h"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "SEGGER_SYSVIEW.h"
#include "tasks/task.h"

// message queue test function and variables // 10 Nachrichten, jede 4 Byte groß
void init_message_queue_test(void);
void message_queue_receiver_test(void *args);
void message_queue_sender_test(void *args);

#endif //RTOS_TEST_MESSAGE_QUEUE_H
