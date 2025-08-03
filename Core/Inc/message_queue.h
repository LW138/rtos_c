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
#include "tcb.h"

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
    size_t size;              // Size of the message buffer
    size_t head;              // Index of the next message to be read
    size_t tail;              // Index of the next message to be written
    size_t count;             // Number of messages currently in the queue

    MessageQueue_WaitingTask_t*  recv_waiters;  // Tasks, die auf eine Nachricht warten
    MessageQueue_WaitingTask_t*  send_waiters;  // Tasks, die auf freien Platz warten
} MessageQueue_t;


/**
 * @brief  Create a message queue
 * @param  queue     pointer to a message queue structure
 * @param  name      name of the message queue (for debugging purposes)
 * @param  buffer    buffer for the messages
 * @param  max_msgs  max number of messages in the queue
 * @param  msg_size  size of each message in the queue
 * @return 0 on success, <0 on error
 */
int mq_create(MessageQueue_t *queue,
              const char *name,
              void *buffer,
              size_t max_msgs,
              size_t msg_size);

/**
 * @brief  delete a message from the queue (blocking until a message is available)
 * @param  queue pointer to the message queue
 */
void mq_delete(MessageQueue_t *queue);

/**
 * @brief  send a message to the queue (blocking until space is available)
 * @param  queue pointer to the message queue
 * @param  msg  message to send
 * @param  msg_size size of the message to send
 * @return 0 on success, <0 on error
 */
int mq_send(MessageQueue_t *queue, const void *msg, size_t msg_size);

/**
 * @brief  receive a message from the queue (blocking until a message is available)
 * @param  queue pointer to the message queue
 * @param  msg pointer to the buffer where the message will be stored
 * @param  msg_size size of the message buffer
 * @return 0 on success, <0 on error
 */
int mq_recv(MessageQueue_t *queue, void *msg, size_t msg_size);



#endif //RTOS_MQUEUE_H

/** @} */ /* Ende der MessageQueue-Gruppe */