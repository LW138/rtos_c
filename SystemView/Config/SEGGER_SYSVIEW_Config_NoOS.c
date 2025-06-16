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
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void SEGGER_SYSVIEW_Conf(void) {
    _EnableDWT();
    SEGGER_SYSVIEW_Init(SYSVIEW_CPU_FREQ, SYSVIEW_CPU_FREQ, NULL, NULL);
    SEGGER_SYSVIEW_SetRAMBase(0x20000000);
}

U32 SEGGER_SYSVIEW_X_GetTimestamp(void) {
    return DWT->CYCCNT;
}

U32 SEGGER_SYSVIEW_X_GetInterruptId(void) {
    return __get_IPSR();
}