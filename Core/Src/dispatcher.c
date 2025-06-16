//
// Created by luca on 06.05.25.
//


#include "dispatcher.h"
#include "stm32l475xx.h"
#include "core_cm4.h"
#include "sched.h"
#include "tcb.h"
#include "SEGGER_SYSVIEW.h"


volatile bool first_switch = true;

void context_switch() {
    if (current_task) {
        SEGGER_SYSVIEW_PrintfHost("Context-Switch intialized from task %u (Prio: %u, State: %u)",
                                  (unsigned int)current_task->task_id,
                                  (unsigned int)current_task->priority,
                                  (unsigned int)current_task->state);

        // protocol Task-Stop
        SEGGER_SYSVIEW_OnTaskStopReady(current_task->task_id, 0);
    } else {
        SEGGER_SYSVIEW_PrintfHost("Context-Switch without current task (first switch?)");
    }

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
    if (next_task) {
        uint8_t next_id = next_task->task_id;
        uint8_t next_prio = next_task->priority;
        uint32_t next_sp = (uint32_t)next_task->task_sp;
        uint8_t next_state = next_task->state;

        // detailed logging of new task
        SEGGER_SYSVIEW_PrintfHost("TASK Change to Task %u (Prio: %u, SP: 0x%08x, State: %u)",
                                  (unsigned int)next_id,
                                  (unsigned int)next_prio,
                                  next_sp,
                                  (unsigned int)next_state);

        // protocol Task-Actiavation
        SEGGER_SYSVIEW_OnTaskStartExec(next_task->task_id);
    } else {
        SEGGER_SYSVIEW_PrintfHost("WARNING: next_task is NULL!");
    }

    // trigger PEndSV interrupt
    SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk;
}