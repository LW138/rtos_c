/**
 * @file    dispatcher.h
 * @brief   PendSV-based context switching interface for RTOS
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-02
 *
 * This module provides the PendSV-driven dispatcher
 * functions to perform context switches between tasks.
 */

/** @defgroup Dispatcher Dispatcher
 *  @brief    Context switch and PendSV trigger routines
 *  @{
 */

#ifndef RTOS_DISPATCHER_H
#define RTOS_DISPATCHER_H

#include "tasks/task.h"
#include <stdbool.h>

#if ENABLE_LOGGING_IN_SCHEDULING
#define DISPATCH_LOGF(fmt, ...) SEGGER_SYSVIEW_PrintfHost("[DISPATCH]: " fmt, ##__VA_ARGS__)
#else
#define DISPATCH_LOGF(fmt, ...) do {} while (0)
#endif

/**
 * @brief  Flag indicating if the first context switch has occurred
 */
extern bool first_switch;

/**
 * @brief  Perform a context switch to the next task.
 *
 * This function marks the context switch event for tracing
 * and invokes the PendSV interrupt to save the current task's
 * context and restore the next task's context.
 */
void context_switch(void);

/**
 * @brief  Trigger the PendSV interrupt.
 *
 * Logs task activation information and sets the PendSV
 * pending bit to initiate the context switch sequence.
 */
void trigger_pendsv(void);

/**
 * @brief  Initialize PendSV interrupt priority.
 *
 * Configures PendSV to the lowest possible priority so that
 * it only runs when no other exceptions are active.
 */
void init_pendsv(void);


#endif // RTOS_DISPATCHER_H

/** @} */ /* end of Dispatcher group */
