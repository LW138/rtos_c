//
// Created by luca on 09.08.25.
//

#include "test/tests.h"
#define MESSAGE_QUEUE_SEND 90

/*
 *
 *   Example Task Tests
 *
 */
void example_task(void *args) {
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("11111");
        HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
        HAL_Delay(100);

    }
}

void example_task2(void *args) {
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("22222");
        HAL_GPIO_TogglePin(LED3_WIFI__LED4_BLE_GPIO_Port, LED3_WIFI__LED4_BLE_Pin);
        HAL_Delay(500);
        delay_blocking(500);
    }
}

void example_task3(void *args) {
    while (1) {
        SEGGER_SYSVIEW_PrintfHost("33333");
        HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
        HAL_Delay(500);
        delay_non_blocking(get_current_task(), 2000);
    }
}
