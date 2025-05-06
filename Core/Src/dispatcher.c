//
// Created by luca on 06.05.25.
//


#include "dispatcher.h"
#include "stm32l475xx.h"
#include "core_cm4.h"
#include "cmsis_gcc.h"


void save_context(){
    trigger_pendsv();
}


/*
 * This function initializes the PendSV interrupt.
 * PendSV should have the lowest priority. It should only trigger if there is no other interrupt available
 */
void init_pendsv(){
    NVIC_SetPriority(PendSV_IRQn, 0xFF);
}


/*
 * This function triggers the PendSV interrupt handler. This is used to help performing a context switch and safe
 * the current task's context automatically to the MSP.
 */
void trigger_pendsv(void) {
    // this sets the PendSV interrupt to be pending
    SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk;

    // this ensures that the instruction is executed
    __DSB();

    //this ensures that the PendSV interrupt is executed
    __ISB();
}