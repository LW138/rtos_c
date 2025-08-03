/*********************************************************************
*                    SEGGER Microcontroller GmbH                     *
*                        The Embedded Experts                        *
**********************************************************************
*                                                                    *
*            (c) 1995 - 2021 SEGGER Microcontroller GmbH             *
*                                                                    *
*       www.segger.com     Support: support@segger.com               *
*                                                                    *
**********************************************************************
*                                                                    *
*       SEGGER SystemView * Real-time application analysis           *
*                                                                    *
**********************************************************************
*                                                                    *
* All rights reserved.                                               *
*                                                                    *
* SEGGER strongly recommends to not make any changes                 *
* to or modify the source code of this software in order to stay     *
* compatible with the SystemView and RTT protocol, and J-Link.       *
*                                                                    *
* Redistribution and use in source and binary forms, with or         *
* without modification, are permitted provided that the following    *
* condition is met:                                                  *
*                                                                    *
* o Redistributions of source code must retain the above copyright   *
*   notice, this condition and the following disclaimer.             *
*                                                                    *
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND             *
* CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,        *
* INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF           *
* MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE           *
* DISCLAIMED. IN NO EVENT SHALL SEGGER Microcontroller BE LIABLE FOR *
* ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR           *
* CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT  *
* OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;    *
* OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF      *
* LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT          *
* (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE  *
* USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH   *
* DAMAGE.                                                            *
*                                                                    *
**********************************************************************
*                                                                    *
*       SystemView version: 3.32                                    *
*                                                                    *
**********************************************************************
-------------------------- END-OF-HEADER -----------------------------

File    : SEGGER_SYSVIEW_Conf.h
Purpose : SEGGER SystemView configuration file.
          Set defines which deviate from the defaults (see SEGGER_SYSVIEW_ConfDefaults.h) here.          
Revision: $Rev: 21292 $

Additional information:
  Required defines which must be set are:
    SEGGER_SYSVIEW_GET_TIMESTAMP
    SEGGER_SYSVIEW_GET_INTERRUPT_ID
  For known compilers and cores, these might be set to good defaults
  in SEGGER_SYSVIEW_ConfDefaults.h.
  
  SystemView needs a (nestable) locking mechanism.
  If not defined, the RTT locking mechanism is used,
  which then needs to be properly configured.
*/

// SystemView/Config/SEGGER_SYSVIEW_Conf.h
#ifndef SEGGER_SYSVIEW_CONF_H
#define SEGGER_SYSVIEW_CONF_H

/*********************************************************************
*
*       Defines, configurable
*
**********************************************************************
*/
// Die Frequenz des CPU-Kerns.
#define SEGGER_SYSVIEW_CPU_FREQ         SystemCoreClock
// Die Frequenz des Zeitstempel-Zählers (DWT_CYCCNT zählt mit CPU-Takt).

#define SEGGER_SYSVIEW_TIMESTAMP_FREQ   SystemCoreClock
#define SEGGER_SYSVIEW_RTT_BUFFER_SIZE (16*1024)

// Definieren Sie die Frequenz des SysTick-Timers.
// Standardmäßig ist der SysTick in STM32-Projekten auf 1000 Hz (1ms pro Tick) konfiguriert.
// Diese Definition ist entscheidend für die korrekte Zeitanzeige in SystemView.
#define SYSTICK_FREQUENCY               1000

// RAM-Basisadresse für SystemView.
#define SEGGER_SYSVIEW_RAM_BASE         0x20000000

// Verwende den vollen 32-Bit DWT-Zykluszähler für maximale Präzision.
#define SEGGER_SYSVIEW_GET_TIMESTAMP()      (*((volatile U32 *)0xE0001004))
#define SEGGER_SYSVIEW_TIMESTAMP_BITS       32

// Lese die aktive Interrupt-Nummer aus dem ICSR-Register.
#define SEGGER_SYSVIEW_GET_INTERRUPT_ID()   (*((volatile U32 *)0xE000ED04) & 0x1FF)

// Locking-Mechanismus für SystemView.
// Leitet die Aufrufe an das RTT-Locking weiter.
#define SEGGER_SYSVIEW_LOCK()               SEGGER_RTT_LOCK()
#define SEGGER_SYSVIEW_UNLOCK()             SEGGER_RTT_UNLOCK()


#define NO_BLOCKING  0
#define BLOCK_FOR_SEMAPHORE_WAITING  1
#define BLOCK_FOR_MUTEX_WAITING   2
#define BLOCK_FOR_DELAY    3


#endif // SEGGER_SYSVIEW_CONF_H

/*************************** End of file ****************************/
