/*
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

#include "test/test_message_queue.h"
#include "tasks/task_manager.h"

// Test-local queue and storage (10 messages, 4 bytes each)
MessageQueue_t message_queue;
uint8_t message_queue_buffer[10 * sizeof(uint32_t)];

void init_message_queue_test(void) {
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing Message Queue Test Tasks");

    // Create and configure the queue used by sender/receiver
    if (create_message_queue(&message_queue, "TestQueue", message_queue_buffer, 10, sizeof(uint32_t)) != 0) {
        SEGGER_SYSVIEW_PrintfHost("Message Queue: creation failed");
    }

    // create idle task
    task_create(&idle_task, idle, 0, 10, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING); // Set idle task to ready state

    // create receiver task
    task_create(&task_list[0],  message_queue_receiver_test, 1, 3, 200, NULL);
    change_task_state(&task_list[0], TASK_READY, NO_BLOCKING);

    // create sender task
    task_create(&task_list[1], message_queue_sender_test, 2, 3, 200, NULL);
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING);
}

void message_queue_receiver_test(void *args) {
    (void)args;
    int value = 0;
    while (1) {
        if (receive_from_message_queue(&message_queue, &value, sizeof(value)) == 0) {
            SEGGER_SYSVIEW_PrintfHost("Consumer: received %d", value);
        } else {
            SEGGER_SYSVIEW_PrintfHost("Consumer: queue empty");
        }
        HAL_Delay(1000);
    }
}

void message_queue_sender_test(void *args) {
    (void)args;
    int value = 0;
    while (1) {
        if (send_to_message_queue(&message_queue, &value, sizeof(value)) == 0) {
            SEGGER_SYSVIEW_PrintfHost("Producer: sent %d", value);
            value++;
        } else {
            SEGGER_SYSVIEW_PrintfHost("Producer: queue full, failed to send %d", value);
        }
        HAL_Delay(300);
    }
}
