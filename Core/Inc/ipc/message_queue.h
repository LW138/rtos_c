/**
 * @file    message_queue.h
 * @brief   FIFO-Message-Queue-Interface for RTOS Tasks
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-02
 *
 * This module provides a FIFO message queue interface for
 * uni-directional communication between tasks in an RTOS environment.
 */

/** @defgroup MessageQueue Message Queue
 *  @brief RTOS-Message-Queue for uni-directional communication between tasks
 *  @{
 */

#ifndef RTOS_MQUEUE_H
#define RTOS_MQUEUE_H

#include <stdint.h>
#include <stddef.h>
#include "tasks/tcb.h"
#include "config/conf.h"

#if ENABLE_LOGGING_IN_MQUEUE
#define MQ_LOGF(fmt, ...) SEGGER_SYSVIEW_PrintfHost("[MQ] " fmt, ##__VA_ARGS__)
#else
#define MQ_LOGF(fmt, ...) do {} while (0)
#endif


/**
 * @brief  Structure representing a task that is waiting for a message in the queue ordered in a linked list.
 */
typedef struct message_queue_waiting_task {
    TCB_t* task; // Pointer to the task that is waiting for the message queue
    struct message_queue_waiting_task* next; // Pointer to the next waiting task in the queue
} MessageQueue_WaitingTask_t;

/**
 * @brief  Message Queue structure
 */
typedef struct{
    const char *name;
    uint8_t* buffer;          // Pointer to the message buffer
    size_t length;            // Maximum number of messages in the queue
    size_t item_size;         // Size of each message in the queue
    size_t head;              // Index of the next message to be read
    size_t tail;              // Index of the next message to be written
    size_t count;             // Number of messages currently in the queue
} MessageQueue_t;

/**
 * @brief  Create a message queue
 * @param  queue     pointer to a message queue structure
 * @param  name      name of the message queue (for debugging purposes)
 * @param  buffer    buffer for the messages
 * @param  length    maximum number of messages in the queue
 * @param  item_size size of each message in the queue
 * @return 0 on success, <0 on error
 */
int create_message_queue(MessageQueue_t *queue, const char *name, void *buffer, size_t length, size_t item_size);

/**
 * @brief Sends an item into the queue (non-blocking).
 * @param queue   Pointer to initialized queue
 * @param data Pointer to item data
 * @param size Size of data; must equal item_size
 * @return 0 on success, -1 if queue full, -2 on size mismatch
 */
int send_to_message_queue(MessageQueue_t *queue, const void *data, size_t size);

/**
 * @brief Receives an item from the queue (non-blocking).
 * @param queue    Pointer to initialized queue
 * @param data Pointer to buffer to receive data
 * @param size Size of buffer; must equal item_size
 * @return 0 on success, -1 if queue empty, -2 on size mismatch
 */
int receive_from_message_queue(MessageQueue_t *queue, void *data, size_t size);

/**
 * @brief  delete a message from the queue (blocking until a message is available)
 * @param  queue pointer to the message queue
 * @return 0 on success, -1 if queue empty, -2 on size mismatch
 */
int delete_message_queue(MessageQueue_t *queue);


#endif //RTOS_MQUEUE_H

/** @} */ /* Ende der MessageQueue-Gruppe */
