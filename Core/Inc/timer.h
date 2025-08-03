/**
 * @file    timer.h
 * @brief   System Tick Timer configuration for RTOS
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-02
 *
 * This module initializes and configures the SysTick timer
 * to generate RTOS scheduler ticks at a fixed interval.
 */

/** @defgroup Timer Timer
 *  @brief    SysTick timer initialization and handling
 *  @{
 */

#ifndef RTOS_TIMER_H
#define RTOS_TIMER_H

/**
 * @brief   Initialize the SysTick timer to generate periodic interrupts.
 *
 * Configures the SysTick reload value based on the system core clock
 * and desired tick frequency, enables the interrupt, and starts the timer.
 */
void init_sys_tick_timer(void);

#endif // RTOS_TIMER_H

/** @} */ /* end of Timer group */