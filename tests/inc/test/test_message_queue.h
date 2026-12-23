/**
 * @file test/test_message_queue.h
 * @brief
 * Message Queue Test
 *
 * Demonstrates a simple producer/consumer setup using a FIFO message queue.
 * Initializes an idle task plus a sender and a receiver task. The sender
 * enqueues 32-bit integers periodically, the receiver dequeues and logs them.
 *
 * How to run:
 * 1. Call `init_message_queue_test()` during system initialization.
 * 2. Observe the sender and receiver tasks in SystemView.
* 3. The sender will send integers starting from 0, and the receiver will log them.
 */


#ifndef RTOS_TEST_MESSAGE_QUEUE_H
#define RTOS_TEST_MESSAGE_QUEUE_H

#include "ipc/message_queue.h"
#include "sync/delay.h"
#include "main.h"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "SEGGER_SYSVIEW.h"
#include "tasks/task.h"

/**
 * @brief Initializes the message queue test (idle + producer/consumer tasks).
 */
void init_message_queue_test(void);

/**
 * @brief Receiver task: dequeues 32-bit integers and logs them.
 * @param args Unused
 */
void message_queue_receiver_test(void *args);

/**
 * @brief Sender task: enqueues 32-bit integers periodically and logs the result.
 * @param args Unused
 */
void message_queue_sender_test(void *args);

#endif //RTOS_TEST_MESSAGE_QUEUE_H
