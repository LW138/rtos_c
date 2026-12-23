/**
* @file    timer.c
 * @brief   System Tick Timer configuration for RTOS
 * @ingroup Timer
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/


#include "sync/timer.h"
#include "stm32l4xx.h"
#include "SEGGER_SYSVIEW.h"

#define TICK_INTERVAL_IN_SEC 0.001 // this is the interval for the SysTick timer in seconds (max 0.2 sec because of 80 MHz clock)

void init_sys_tick_timer(void){
    SEGGER_SYSVIEW_PrintfHost("Initializing SysTick timer with %f seconds interval", TICK_INTERVAL_IN_SEC);

    // the frequency of the system clock is currently 80 mhz

    // the systick register can only contain 24 bit values ( => 16.7 mhz)

    // the biggest interval that can be set is 0.2 sec because 80 mhz * 0.2 sec =~ 16.7 mhz

    uint32_t ticks = (uint32_t)(SystemCoreClock * TICK_INTERVAL_IN_SEC + 0.5); // 1ms ticks

    // check if the ticks value is bigger than the maximum value of the systick register
    if(ticks > 0xFFFFFF) { // 24-Bit Maximum
        // value to big for the systick register
        while(1){
            ticks = 0xFFFFFF; // set to maximum value
        }
    }

    SysTick_Config(ticks);

}
