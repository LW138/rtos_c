//
// Created by luca on 02.06.25.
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

#define SYSVIEW_CPU_FREQ 16000000 // CPU-Frequenz

// DWT-Zähler aktivieren, damit SEGGER_SYSVIEW korrekte Zeitstempel erhält
static void _EnableDWT(void) {
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL           |= DWT_CTRL_CYCCNTENA_Msk;
    ITM->TCR             = ITM_TCR_ITMENA_Msk
                           | ITM_TCR_TSENA_Msk
                           | ITM_TCR_SYNCENA_Msk;
    ITM->TER            |= (1UL << 0);
}

void SEGGER_SYSVIEW_Conf(void) {
    _EnableDWT();
    SEGGER_SYSVIEW_Init(SystemCoreClock, SystemCoreClock, NULL, NULL);
    SEGGER_SYSVIEW_SetRAMBase(0x20000000);
}

U32 SEGGER_SYSVIEW_X_GetTimestamp(void) {
    return DWT->CYCCNT;
}

U32 SEGGER_SYSVIEW_X_GetInterruptId(void) {
    return __get_IPSR();
}