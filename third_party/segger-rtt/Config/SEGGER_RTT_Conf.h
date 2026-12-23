// RTT/Config/SEGGER_RTT_Conf.h
#ifndef SEGGER_RTT_CONF_H
#define SEGGER_RTT_CONF_H

// Diese Definitionen müssen für C- und Assembler-Code sichtbar sein.
#define SEGGER_RTT_MAX_NUM_UP_BUFFERS      (2)
#define SEGGER_RTT_MAX_NUM_DOWN_BUFFERS    (2)

// Schließt C-spezifische Header und Makros aus, wenn der Assembler kompiliert.
#if !defined(__ASSEMBLER__)

#include <stdint.h> // Für C-Datentypen

// Locking-Implementierung für Cortex-M.
// Stellt sicher, dass RTT-Operationen nicht von Interrupts unterbrochen werden.
#ifdef __GNUC__
#define SEGGER_RTT_LOCK() \
    { \
      uint32_t LockState; \
      __asm volatile ( \
        "mrs %0, basepri \n\t" \
        "mov r1, #32 \n\t"     /* Interrupts mit Prio >= 32 blockieren */ \
        "msr basepri, r1 \n\t" \
        "isb \n\t" \
        "dsb \n\t" \
        : "=r" (LockState) \
        : \
        : "r1" \
      );

#define SEGGER_RTT_UNLOCK() \
      __asm volatile ( \
        "msr basepri, %0 \n\t" \
        : \
        : "r" (LockState) \
        : \
      ); \
    }
#endif

#endif // !defined(__ASSEMBLER__)

#endif // SEGGER_RTT_CONF_H