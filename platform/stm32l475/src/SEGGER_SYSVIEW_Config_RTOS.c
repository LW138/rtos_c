//
// Platform-specific SystemView configuration for STM32L475.
//
/*********************************************************************
*                    SEGGER Microcontroller GmbH                     *
*                        The Embedded Experts                        *
**********************************************************************
* Angepasst für STM32L4 (Cortex-M4)
**********************************************************************
*/

#include "SEGGER_SYSVIEW.h"
#include "stm32l4xx.h"
#include "config/conf.h"


// DWT-Zähler aktivieren, damit SEGGER_SYSVIEW korrekte Zeitstempel erhält
static void _EnableDWT(void) {
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL           |= DWT_CTRL_CYCCNTENA_Msk;
    ITM->TCR             = ITM_TCR_ITMENA_Msk
                           | ITM_TCR_TSENA_Msk
                           | ITM_TCR_SYNCENA_Msk;
    ITM->TER            |= (1UL << 0);
}


void SYSVIEW_X_GetSysDesc(void) {
    SEGGER_SYSVIEW_SendSysDesc("N=RTOS,O=None,D=STM32L4");

    SEGGER_SYSVIEW_NameMarker(SCHED_INIT,           "Init Scheduler");
    SEGGER_SYSVIEW_NameMarker(SCHED_TICK,           "Scheduler Tick");
    SEGGER_SYSVIEW_NameMarker(SCHED_TASK_SELECTION, "Task Selection");
    SEGGER_SYSVIEW_NameMarker(SCHED_CONTEXT_SWITCH, "Context Switch");
    SEGGER_SYSVIEW_NameMarker(MUTEX_LOCKED_MARKER , "Mutex locked");
    SEGGER_SYSVIEW_NameMarker(MUTEX_UNLOCKED_MARKER , "Mutex unlocked");

}

void SEGGER_SYSVIEW_Conf(void) {
    _EnableDWT();
    SEGGER_SYSVIEW_Init(SystemCoreClock, SystemCoreClock, NULL, SYSVIEW_X_GetSysDesc);
    SEGGER_SYSVIEW_SetRAMBase(0x20000000);
}

U32 SEGGER_SYSVIEW_X_GetTimestamp(void) {
    return DWT->CYCCNT;
}

U32 SEGGER_SYSVIEW_X_GetInterruptId(void) {
    return __get_IPSR();
}