/**
 * @file    message_queue.c
 * @brief   Implementation of message queue functions
 * @ingroup MessageQueue
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

#include <string.h>
#include "ipc/message_queue.h"
#include "tasks/task.h"
#include "SEGGER_SYSVIEW.h"


int create_message_queue(MessageQueue_t *queue, const char *name, void *buffer, size_t length, size_t item_size) {
    if (queue == NULL || buffer == NULL || name == NULL || length == 0 || item_size == 0) {
        return -1; // Invalid parameters
    }

    MQ_LOGF("Creating message queue");

    queue->name = name;
    queue->buffer = (uint8_t *)buffer;
    queue->length = length;
    queue->item_size = item_size;
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;

    return 0; // Success
}


int send_to_message_queue(MessageQueue_t *queue, const void *data, size_t size){
    if (size != queue->item_size) {
        return -2;  // size mismatch
    }
    if (queue->count == queue->length) {
        return -1;  // queue full
    }
    memcpy(queue->buffer + (queue->tail * queue->item_size), data, size);
    queue->tail = (queue->tail + 1) % queue->length;
    queue->count++;

    uint32_t value = *(const uint32_t*)data;
    MQ_LOGF("Sending to message queue, value: %u", value);

    return 0;
}

int receive_from_message_queue(MessageQueue_t *queue, void *data, size_t size){
    if (size != queue->item_size) {
        return -2;  // size mismatch
    }
    if (queue->count == 0) {
        return -1;  // queue empty
    }
    memcpy(data, queue->buffer + (queue->head * queue->item_size), size);
    queue->head = (queue->head + 1) % queue->length;
    queue->count--;

    uint32_t value = *(const uint32_t*)data;
    MQ_LOGF("Receiving from message queue, value: %u", value);
    return 0;
}


int delete_message_queue(MessageQueue_t *queue){
    if (!queue) {
        return -1;
    }

    MQ_LOGF("Deleting message queue '%s'", queue->name);

    queue->buffer    = NULL;
    queue->length    = 0;
    queue->item_size = 0;
    queue->head      = 0;
    queue->tail      = 0;
    queue->count     = 0;
    return 0;
}