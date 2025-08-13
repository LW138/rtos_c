/**
 * @file test_message_queue.h
 * @brief Producer/consumer test using a FIFO message queue.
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
