//
// Created by niki0 on 06.05.2025.
//
#include "tasks/task_manager.h"

#include "main.h"
#include "tasks/task.h"
#include "SEGGER_SYSVIEW.h"
#include "audio/mic.h"

TCB_t task_list[NUMBER_OF_TASKS];
TCB_t idle_task;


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
    task_create(&idle_task, idle, 0, 15, 500, NULL);
    change_task_state(&idle_task, TASK_READY, NO_BLOCKING); // Set idle task to ready state

    // create the first task
    task_create(&task_list[0], mic_read, 1, 3, 200, NULL);
    change_task_state(&task_list[0], TASK_READY, NO_BLOCKING); // Set first task to ready state

    // create the second task
    task_create(&task_list[1], audio_threshold_check, 2, 2, 200, NULL);
    change_task_state(&task_list[1], TASK_READY, NO_BLOCKING); // Set second task to ready state

    task_create(&task_list[2], send_audio_peak, 3, 2, 200, NULL);
    change_task_state(&task_list[2], TASK_READY, NO_BLOCKING);

    // create the third task
    task_create(&task_list[3], mqtt_yield_task, 4, 4, 200, NULL);
    //change_task_state(&task_list[3], TASK_READY, NO_BLOCKING); // Set third task to ready state
    SEGGER_SYSVIEW_PrintfHost("Tasks initialized successfully");
}