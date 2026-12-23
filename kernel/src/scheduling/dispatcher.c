/**
* @file    dispatcher.c
 * @brief   Implementation of PendSV-driven dispatcher routines
 * @ingroup Dispatcher
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
 * Defines context switch, PendSV initialization,
 * and PendSV trigger behavior with debug tracing.
*/

#include "scheduling/dispatcher.h"
#include "stm32l475xx.h"
#include "core_cm4.h"
#include "scheduling/sched.h"
#include "tasks/task_manager.h"
#include "tasks/tcb.h"
#include "SEGGER_SYSVIEW.h"

/**
 * @brief  Indicates if this is the first context switch invocation
 */
bool first_switch = true;

void context_switch(void) {
    SCHED_MARK(SCHED_CONTEXT_SWITCH);

    if (current_task && current_task != next_task) {
        DISPATCH_LOGF("Context-Switch from task %u (Prio: %u, State: %u) to task %u (Prio: %u, State: %u)",
                (unsigned int)current_task->u8TaskId,
                (unsigned int)current_task->u8TaskPrio,
                (unsigned int)current_task->eTaskState,
                (unsigned int)next_task->u8TaskId,
                (unsigned int)next_task->u8TaskPrio,
                (unsigned int)next_task->eTaskState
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
        uint8_t nid   = next_task->u8TaskId;
        uint8_t nprio = next_task->u8TaskPrio;
        uint32_t nsp  = next_task->u32TaskSP;
        uint8_t nst   = next_task->eTaskState;

        DISPATCH_LOGF("Activating Task %u (Prio: %u, SP: 0x%08x, State: %u)",
                (unsigned int)nid,
                (unsigned int)nprio,
                nsp,
                (unsigned int)nst
        );

        if(nid == IDLE_TASK_ID) {
            DISPATCH_LOGF("Switching to idle task");
        }else{
            SEGGER_SYSVIEW_OnTaskStartExec(next_task->u8TaskId);
        }

    } else {
        DISPATCH_LOGF("WARNING: next_task is NULL -> dispatching not possible!");
    }

    /* Trigger the PendSV interrupt to perform the context switch */
    SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk;
}