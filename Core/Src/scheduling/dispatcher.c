/**
 * @file    dispatcher.c
 * @ingroup Dispatcher
 * @brief   Implementation of PendSV-driven dispatcher routines
 * @date    2025-08-02
 *
 * Defines context switch, PendSV initialization,
 * and PendSV trigger behavior with debug tracing.
 */

#include "scheduling/dispatcher.h"
#include "stm32l475xx.h"
#include "core_cm4.h"
#include "scheduling/sched.h"
#include "tasks/tcb.h"
#include "SEGGER_SYSVIEW.h"

/**
 * @brief  Indicates if this is the first context switch invocation
 */
bool first_switch = true;

void context_switch(void) {
    SEGGER_SYSVIEW_Mark(SCHED_CONTEXT_SWITCH);

    if (current_task && current_task != next_task) {
        SEGGER_SYSVIEW_PrintfHost(
                "Context-Switch from task %u (Prio: %u, State: %u) to task %u (Prio: %u, State: %u)",
                (unsigned int)current_task->task_id,
                (unsigned int)current_task->priority,
                (unsigned int)current_task->state,
                (unsigned int)next_task->task_id,
                (unsigned int)next_task->priority,
                (unsigned int)next_task->state
        );
    }

    trigger_pendsv();
}

void init_pendsv(void) {
    /**
     * PendSV must have the lowest priority so that it
     * only executes when no other exception is active.
     */
    NVIC_SetPriority(PendSV_IRQn, 0xFF);
}

void trigger_pendsv(void) {
    if (next_task) {
        uint8_t nid   = next_task->task_id;
        uint8_t nprio = next_task->priority;
        uint32_t nsp  = (uint32_t)next_task->task_sp;
        uint8_t nst   = next_task->state;

        SEGGER_SYSVIEW_PrintfHost(
                "Activating Task %u (Prio: %u, SP: 0x%08x, State: %u)",
                (unsigned int)nid,
                (unsigned int)nprio,
                nsp,
                (unsigned int)nst
        );
        //SEGGER_SYSVIEW_OnTaskStartReady((U32)current_task);
        SEGGER_SYSVIEW_OnTaskStartExec(next_task->task_id);
    } else {
        SEGGER_SYSVIEW_PrintfHost("WARNING: next_task is NULL!");
    }

    /* Trigger the PendSV interrupt to perform the context switch */
    SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk;
}