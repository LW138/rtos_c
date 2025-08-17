/**
* @file    task_manager.c
 * @brief   Task manager implementation for RTOS
 * @ingroup TaskManager
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

#include "tasks/task_manager.h"
#include "main.h"
#include "tasks/task.h"
#include "SEGGER_SYSVIEW.h"
#include "audio/mic.h"
#include "mqtt/mqtt.h"

TCB_sctTCB_t task_list[NUMBER_OF_TASKS];
TCB_sctTCB_t idle_task;

extern MQTTClient client; // MQTT client instance

void idle(void *args){
    while (1) {
        HAL_Delay(100); // Sleep for 100ms to reduce CPU usage
        // Idle task does nothing, just waits for context switch
    }
}


void init_tasks(void) {
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing tasks");
    //create idle task
    task_create(&idle_task, idle, IDLE_TASK_ID, 15, "IDLE", NULL);

    // create the first task for microphone reading
    task_create(&task_list[0], mic_read, 1, 3, "Mic Reader", NULL);
    change_task_state(&task_list[0], TaskState_Ready, NO_BLOCKING); // Set first task to ready state

    // create the second task for audio threshold checking
    task_create(&task_list[1], audio_threshold_check, 2, 2, "Audio Tres Checker",NULL);
    change_task_state(&task_list[1], TaskState_Ready, NO_BLOCKING); // Set second task to ready state

    // create the third task for MQTT communication
    task_create(&task_list[2], mqtt_task, 3, 4, "MQTT Sender", NULL);
    change_task_state(&task_list[2], TaskState_Ready, NO_BLOCKING);

    SEGGER_SYSVIEW_PrintfHost("Tasks initialized successfully");
}