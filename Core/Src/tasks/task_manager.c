//
// Created by niki0 on 06.05.2025.
//
#include "tasks/task_manager.h"

#include "main.h"
#include "tasks/task.h"
#include "SEGGER_SYSVIEW.h"
#include "audio/mic.h"

TCB_sctTCB_t task_list[NUMBER_OF_TASKS];
TCB_sctTCB_t idle_task;



void idle(void *args){
    int count = 0;
    while (1) {
        // Idle task does nothing, just waits for context switch
        count++;
        if (count == 5) {
            count = 0;
            //     context_switch();
        }
    }
}


void init_tasks(void) {

    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing tasks");
    //create idle task
    task_create(&idle_task, idle, IDLE_TASK_ID, 15, NULL);

    // create the first task
    task_create(&task_list[0], mic_read, 1, 3, NULL);
    change_task_state(&task_list[0], TaskState_Ready, NO_BLOCKING); // Set first task to ready state

    // create the second task
    task_create(&task_list[1], audio_threshold_check, 2, 2, NULL);
    change_task_state(&task_list[1], TaskState_Ready, NO_BLOCKING); // Set second task to ready state

    task_create(&task_list[2], send_audio_peak, 3, 2, NULL);
    change_task_state(&task_list[2], TaskState_Ready, NO_BLOCKING);

    // create the third task
    task_create(&task_list[3], mqtt_yield_task, 4, 4, NULL);
    //change_task_state(&task_list[3], TASK_READY, NO_BLOCKING); // Set third task to ready state
    SEGGER_SYSVIEW_PrintfHost("Tasks initialized successfully");
}