/**
 * @file    sched.c
 * @brief   implementation of the RTOS scheduler
 * @ingroup Scheduler
 * @date    2025-08-02
 *
*/

#include <stdlib.h>
#include <string.h>
#include "message_queue.h"
#include "task.h"


int mq_create(MessageQueue_t *queue,
              const char *name,
              void *buffer,
              size_t max_msgs,
              size_t msg_size) {
    if (queue == NULL || buffer == NULL || name == NULL || max_msgs == 0 || msg_size == 0) {
        return -1; // Invalid parameters
    }

    queue->name = name;
    queue->buffer = (uint8_t *)buffer;
    queue->size = max_msgs * msg_size;
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
    queue->recv_waiters = NULL;
    queue->send_waiters = NULL;

    return 0; // Success
}



int mq_send(MessageQueue_t *queue, const void *msg, size_t msg_size) {
    if (queue == NULL || msg == NULL || msg_size == 0 || queue->count >= queue->size / msg_size) {
        return -1; // Invalid parameters or queue full
    }

    // Copy the message to the buffer
    size_t index = (queue->tail * msg_size) % queue->size;
    memcpy(queue->buffer + index, msg, msg_size);
    queue->tail = (queue->tail + 1) % (queue->size / msg_size);
    queue->count++;

    // Notify waiting tasks if any
    if (queue->recv_waiters != NULL) {
        MessageQueue_WaitingTask_t *waking_task = queue->recv_waiters;
        queue->recv_waiters = waking_task->next;
        free(waking_task);
        // Change task state to ready (not implemented here)
    }

    return 0; // Success
}

int mq_recv(MessageQueue_t *queue, void *msg, size_t msg_size) {
    if (queue == NULL || msg == NULL || msg_size == 0 || queue->count == 0) {
        return -1; // Invalid parameters or queue empty
    }

    // Copy the message from the buffer
    size_t index = (queue->head * msg_size) % queue->size;
    memcpy(msg, queue->buffer + index, msg_size);
    queue->head = (queue->head + 1) % (queue->size / msg_size);
    queue->count--;

    // Notify waiting tasks if any
    if (queue->send_waiters != NULL) {
        MessageQueue_WaitingTask_t *waking_task = queue->send_waiters;
        queue->send_waiters = waking_task->next;
        free(waking_task);
        // Change task state to ready (not implemented here)
    }

    return 0; // Success
}

void mq_delete(MessageQueue_t *queue) {
    if (queue == NULL) {
        return; // Nothing to delete
    }

    // Free the waiting tasks
    MessageQueue_WaitingTask_t *current = queue->recv_waiters;
    while (current != NULL) {
        MessageQueue_WaitingTask_t *next = current->next;
        free(current);
        current = next;
    }
    queue->recv_waiters = NULL;

    current = queue->send_waiters;
    while (current != NULL) {
        MessageQueue_WaitingTask_t *next = current->next;
        free(current);
        current = next;
    }
    queue->send_waiters = NULL;

    // Clear the queue structure
    memset(queue, 0, sizeof(MessageQueue_t));
}