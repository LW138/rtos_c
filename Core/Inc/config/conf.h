//
// Created by luca on 09.08.25.
//

#ifndef RTOS_CONF_H
#define RTOS_CONF_H

// No Logging for PENDSV because we experienced hard faults while using it
#define ENABLE_LOGGING_IN_ISR 0
#define ENABLE_LOGGING_IN_MQUEUE 0
#define ENABLE_LOGGING_IN_MUTEX 0
#define ENABLE_LOGGING_IN_SEMAPHORE 0
#define ENABLE_LOGGING_IN_AUDIO_PROCESSING 0
#define ENABLE_LOGGING_IN_SCHEDULING 1

#endif //RTOS_CONF_H
