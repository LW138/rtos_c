//
// Created by luca on 02.06.25.
//


#include "SEGGER_RTT_Conf.h"
#include "SEGGER_RTT.h"

// RTT Control Block
#if SEGGER_RTT_SECTION_ATTRIBUTE_BSS
// Define the RTT Control Block in a dedicated section.
SEGGER_RTT_SECTION_ATTRIBUTE_BSS SEGGER_RTT_CB _SEGGER_RTT;
#else
// Define the RTT Control Block as a global variable.
SEGGER_RTT_CB _SEGGER_RTT;
#endif

// RTT Buffer für Up-Channel 0
#if SEGGER_RTT_SECTION_ATTRIBUTE_BSS
// Define the buffer in a dedicated section.
SEGGER_RTT_SECTION_ATTRIBUTE_BSS static char _acUpBuffer[SEGGER_RTT_MAX_NUM_UP_BUFFERS][BUFFER_SIZE_UP];
#else
// Define the buffer as a global variable.
static char _acUpBuffer[SEGGER_RTT_MAX_NUM_UP_BUFFERS][BUFFER_SIZE_UP];
#endif

// RTT Buffer für Down-Channel 0
#if SEGGER_RTT_SECTION_ATTRIBUTE_BSS
// Define the buffer in a dedicated section.
SEGGER_RTT_SECTION_ATTRIBUTE_BSS static char _acDownBuffer[SEGGER_RTT_MAX_NUM_DOWN_BUFFERS][BUFFER_SIZE_DOWN];
#else
// Define the buffer as a global variable.
static char _acDownBuffer[SEGGER_RTT_MAX_NUM_DOWN_BUFFERS][BUFFER_SIZE_DOWN];
#endif

// Initialisiere RTT Control Block und Buffer
const SEGGER_RTT_CB* SEGGER_RTT_Init(void) {
    _SEGGER_RTT.aUp[0].sName        = "Terminal";
    _SEGGER_RTT.aUp[0].pBuffer      = _acUpBuffer[0];
    _SEGGER_RTT.aUp[0].SizeOfBuffer = sizeof(_acUpBuffer[0]);
    _SEGGER_RTT.aUp[0].RdOff        = 0u;
    _SEGGER_RTT.aUp[0].WrOff        = 0u;
    _SEGGER_RTT.aUp[0].Flags        = SEGGER_RTT_MODE_NO_BLOCK_SKIP;

    _SEGGER_RTT.aDown[0].sName        = "Terminal";
    _SEGGER_RTT.aDown[0].pBuffer      = _acDownBuffer[0];
    _SEGGER_RTT.aDown[0].SizeOfBuffer = sizeof(_acDownBuffer[0]);
    _SEGGER_RTT.aDown[0].RdOff        = 0u;
    _SEGGER_RTT.aDown[0].WrOff        = 0u;
    _SEGGER_RTT.aDown[0].Flags        = SEGGER_RTT_MODE_NO_BLOCK_SKIP;

    return &_SEGGER_RTT;
}