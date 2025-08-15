//
// Created by luca on 09.08.25.
//

#ifndef RTOS_CONF_H
#define RTOS_CONF_H

#define SCHEDULING_TIME_INTERVAL_IN_MS 200

#define SCHED_INIT             0  /**< Marker: Scheduler-Initalization */
#define SCHED_TICK             1  /**< Marker: Scheduler-Tick */
#define SCHED_TASK_SELECTION   2  /**< Marker: Task-Selection */
#define SCHED_CONTEXT_SWITCH   3  /**< Marker: Context Switch */

#define MUTEX_LOCKED_MARKER           11
#define MUTEX_UNLOCKED_MARKER         12
#define SEMAPHORE_TAKE_MARKER         21
#define SEMAPHORE_GIVE_MARKER         22

#define NO_BLOCKING  0
#define BLOCK_FOR_SEMAPHORE_WAITING  1
#define BLOCK_FOR_MUTEX_WAITING   2
#define BLOCK_FOR_DELAY    3

// No Logging for PENDSV because we experienced hard faults while using it
#define ENABLE_LOGGING_IN_ISR 0
#define ENABLE_LOGGING_IN_MQUEUE 1
#define ENABLE_LOGGING_IN_MUTEX 0
#define ENABLE_LOGGING_IN_SEMAPHORE 1
#define ENABLE_LOGGING_IN_AUDIO_PROCESSING 1
#define ENABLE_LOGGING_IN_SCHEDULING 1

#endif //RTOS_CONF_H
