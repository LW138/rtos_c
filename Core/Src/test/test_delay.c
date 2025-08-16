//
// Created by luca on 16.08.25.
//

#include "test/test_delay.h"


void init_delay_test() {
    // Note: the higher the priority value, the lower the priority of the task
    SEGGER_SYSVIEW_PrintfHost("Initializing Delay Test Tasks");
    // create idle task
    task_create(&idle_task, idle, IDLE_TASK_ID, 15, "IDLE", NULL);

    // create two worker tasks that test blocking and non-blocking delays
    task_create(&task_list[0],  test_blocking, 1, 2,"Blocking Test Task", NULL);
    change_task_state(&task_list[0], TaskState_Ready,  NO_BLOCKING);

    task_create(&task_list[1], test_non_blocking, 2, 2, "Non-Blocking Test Task",NULL);
    change_task_state(&task_list[1], TaskState_Ready, NO_BLOCKING);

}


void test_non_blocking(void *args) {
    (void)args; // avoid unused parameter warning

    while (1) {
        HAL_Delay(50);
        delay_non_blocking(get_current_task(), 300);
        HAL_Delay(50);
    }
}

void test_blocking(void *args) {
    (void)args; // avoid unused parameter warning
    while (1) {
        HAL_Delay(50);
        delay_blocking(300);
        HAL_Delay(50);
    }
}