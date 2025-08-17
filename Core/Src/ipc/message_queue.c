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
    // Check for invalid parameters
    if (queue == NULL || buffer == NULL || name == NULL || length == 0 || item_size == 0) {
        return -1; // Invalid parameters
    }

    MQ_LOGF("Creating message queue");

    // Initialize queue structure
    queue->name = name;
    queue->buffer = (uint8_t *)buffer; // Assign buffer for queue storage
    queue->length = length;            // Set maximum number of items
    queue->item_size = item_size;      // Set size of each item
    queue->head = 0;                   // Initialize head index
    queue->tail = 0;                   // Initialize tail index
    queue->count = 0;                  // Initialize item count

    return 0; // Success
}

int send_to_message_queue(MessageQueue_t *queue, const void *data, size_t size){
    // Check if data size matches item size
    if (size != queue->item_size) {
        return -2;  // size mismatch
    }
    // Check if queue is full
    if (queue->count == queue->length) {
        return -1;  // queue full
    }
    // Copy data to the tail position in the buffer
    memcpy(queue->buffer + (queue->tail * queue->item_size), data, size);
    // Move tail index forward (circular buffer)
    queue->tail = (queue->tail + 1) % queue->length;
    queue->count++;

    // Log the value sent (assumes uint32_t for logging)
    uint32_t value = *(const uint32_t*)data;
    MQ_LOGF("Sending to message queue, value: %u", value);

    return 0;
}

int receive_from_message_queue(MessageQueue_t *queue, void *data, size_t size){
    // Check if data size matches item size
    if (size != queue->item_size) {
        return -2;  // size mismatch
    }
    // Check if queue is empty
    if (queue->count == 0) {
        return -1;  // queue empty
    }
    // Copy data from the head position in the buffer
    memcpy(data, queue->buffer + (queue->head * queue->item_size), size);
    // Move head index forward (circular buffer)
    queue->head = (queue->head + 1) % queue->length;
    queue->count--;

    // Log the value received (assumes uint32_t for logging)
    uint32_t value = *(const uint32_t*)data;
    MQ_LOGF("Receiving from message queue, value: %u", value);
    return 0;
}

int delete_message_queue(MessageQueue_t *queue){
    // Check for null pointer
    if (!queue) {
        return -1;
    }

    MQ_LOGF("Deleting message queue '%s'", queue->name);

    // Reset all queue fields
    queue->buffer    = NULL;
    queue->length    = 0;
    queue->item_size = 0;
    queue->head      = 0;
    queue->tail      = 0;
    queue->count     = 0;
    return 0;
}