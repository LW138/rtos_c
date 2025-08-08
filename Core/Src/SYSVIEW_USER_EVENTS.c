// SYSVIEW_USER_EVENTS.c
#include <stddef.h>
#include "SEGGER_SYSVIEW.h"
#include "SYSVIEW_USER_EVENTS.h"

// Event-IDs
#define EVENT_MUTEX_INIT   0
#define EVENT_MUTEX_LOCK   1
#define EVENT_MUTEX_UNLOCK 2

// Callback für spätere Host-Reconnects
static void _cbSendModuleDesc(void) {
    // sendet nur bei CONNECT des Viewers
    SEGGER_SYSVIEW_RecordModuleDescription(&MY_MUTEX, NULL);
}

// jetzt öffentlich sichtbar
SEGGER_SYSVIEW_MODULE MY_MUTEX = {
        "M=MY_MUTEX, "
        "0 Mutex Init, "
        "1 Mutex Lock, "
        "2 Mutex Unlock",
        3,                // NumEvents
        0,                // EventOffset
        _cbSendModuleDesc,
        NULL
};

void SYSVIEW_RegisterUserModule(void) {
    // Anmelden – aber nicht hier schon RecordModuleDescription aufrufen!
    SEGGER_SYSVIEW_RegisterModule(&MY_MUTEX);
}
