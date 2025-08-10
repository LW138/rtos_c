
#include "test/test_message_queue.h"
#include "tasks/task_manager.h"
/*
 *
 *  Message Queue Test Functions
 *
 */
MessageQueue_t message_queue;
uint8_t message_queue_buffer[10 * sizeof(uint32_t)];


void init_message_queue_test(void) {
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing Message Queue Test Tasks");
    //create idle task
    task_create(&idle_task, idle, 0, 10, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING); // Set idle task to ready state

    // create the first task
    task_create(&task_list[0],  message_queue_receiver_test, 1, 3, 200, NULL);
    change_task_state(&task_list[0], TASK_READY, NO_BLOCKING); // Set first task to ready state

    // create the second task
    task_create(&task_list[1], message_queue_sender_test, 2, 3, 200, NULL);
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING); // Set second task to ready state
}


void message_queue_receiver_test(void *args) {
    int value = 0;
    while (1) {
        for (;;) {
            if (receive_from_message_queue(&message_queue, &value, sizeof(value)) == 0) {
                SEGGER_SYSVIEW_PrintfHost("Consumer: empfangen %d\n", value);
            } else {
                SEGGER_SYSVIEW_PrintfHost("Consumer: Keine Nachricht in der Queue\n");
            }
            HAL_Delay(1000);  // 1000 ms warten
        } // Simuliere Wartezeit für das Senden

    }
}


void message_queue_sender_test(void *args) {
    int value = 0;
    while (1) {
        for (;;) {
            if (send_to_message_queue(&message_queue, &value, sizeof(value)) == 0) {
                SEGGER_SYSVIEW_PrintfHost("Producer: gesendet %d\n", value);
            } else {
                SEGGER_SYSVIEW_PrintfHost("Producer: Queue voll, konnte %d nicht senden\n", value);
            }
            value++;
            HAL_Delay(300);  // 1000 ms warten
        }// Simuliere Wartezeit für das Empfangen
    }
}
