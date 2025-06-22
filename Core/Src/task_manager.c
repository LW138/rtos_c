//
// Created by niki0 on 06.05.2025.
//
#include "task_manager.h"
#include "task.h"
#include "main.h" // just for task function references
#include "SEGGER_SYSVIEW.h"

TCB_t task_list[NUMBER_OF_TASKS];
TCB_t idle_task;

void init_tasks(void) {

    // Note: the higher the priority value, the lower the priority of the task

    //create idle task
    SEGGER_SYSVIEW_OnTaskCreate(0);
    task_create(&idle_task, idle, 0, 15, 500, NULL);

    // create the first task
    SEGGER_SYSVIEW_OnTaskCreate(1);
    task_create(&task_list[0], medium_priority_task, 1, 4, 200, NULL);

    // create the second task
    SEGGER_SYSVIEW_OnTaskCreate(2);
    task_create(&task_list[1], low_priority_task, 2, 4, 200, NULL);

    // create the third task
    SEGGER_SYSVIEW_OnTaskCreate(3);
    task_create(&task_list[2], high_priority_task, 3, 5, 200, NULL);

    sort_tasks_by_priority();

}


void sort_tasks_by_priority(void) {
    // Sort the task list by priority using a simple bubble sort
    for (uint8_t i = 0; i < NUMBER_OF_TASKS; i++) {
        for (uint8_t j = 0; j < NUMBER_OF_TASKS - i - 1; j++) {
            if (task_list[j].priority > task_list[j + 1].priority) {
                // Swap tasks
                TCB_t temp = task_list[j];
                task_list[j] = task_list[j + 1];
                task_list[j + 1] = temp;
            }
        }
    }
}