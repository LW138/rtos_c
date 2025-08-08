// SYSVIEW_USER_EVENTS.h
#ifndef SYSVIEW_USER_EVENTS_H
#define SYSVIEW_USER_EVENTS_H

#include "SEGGER_SYSVIEW.h"

// Event-IDs (damit mutex.c weiß, was 0,1,2 bedeutet)
#define EVENT_MUTEX_INIT    0
#define EVENT_MUTEX_LOCK    1
#define EVENT_MUTEX_UNLOCK  2

// Registrier-Routine
void SYSVIEW_RegisterUserModule(void);

// Sichtbar machen, damit andere TU’s das Offset lesen können
extern SEGGER_SYSVIEW_MODULE MY_MUTEX;

#endif // SYSVIEW_USER_EVENTS_H
