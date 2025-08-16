/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32l4xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32l4xx_it.h"
#include "SEGGER_SYSVIEW.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "scheduling/sched.h"
#include "scheduling/dispatcher.h"
#include "sync/delay.h"
#include "config/conf.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */
extern DMA_HandleTypeDef hdma_dfsdm1_flt0;
extern DFSDM_Filter_HandleTypeDef hdfsdm1_filter0;

enum { TCB_OFF_SP = offsetof(TCB_sctTCB_t, u32TaskSP) };
_Static_assert(TCB_OFF_SP < 4096, "Offset zu groß für [rX, #imm12]");

extern unsigned long MilliTimer;
/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
static uint32_t ms_ticks = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/

/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M4 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif
   while (1)
  {
  }
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif

}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif
  while (1)
  {
      SEGGER_SYSVIEW_PrintfHost("HardFault occurred!");
      HAL_Delay(500);
  }
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif
  while (1)
  {
      SEGGER_SYSVIEW_PrintfHost("Memory Management Fault occurred!");
      HAL_Delay(500);
  }

    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif
}

/**
  * @brief This function handles Prefetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif
  while (1)
  {
      SEGGER_SYSVIEW_PrintfHost("Bus Fault occurred!");
        HAL_Delay(500);
  }

    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif

}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif

  while (1)
  {
      SEGGER_SYSVIEW_PrintfHost("Usage Fault occurred!");
      HAL_Delay(500);
  }

    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVCall_IRQn 0 */

  /* USER CODE END SVCall_IRQn 0 */
  /* USER CODE BEGIN SVCall_IRQn 1 */

  /* USER CODE END SVCall_IRQn 1 */
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{
  /* USER CODE BEGIN DebugMonitor_IRQn 0 */

  /* USER CODE END DebugMonitor_IRQn 0 */
  /* USER CODE BEGIN DebugMonitor_IRQn 1 */

  /* USER CODE END DebugMonitor_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
//__attribute__((naked))
void PendSV_Handler(void)
{
    __asm volatile(
            "cpsid f\n" //disable interrupts
            );

    if (first_switch){
        __asm volatile (
                "ldr r2, =next_task\n" // ldr loads the address of next_task to r2
                "ldr r2, [r2]\n" // ldr dereferences the pointer to the structure of next_task to r2
                "ldr r0, [r2, #%c[spoff]]\n" // load the task_sp of next_task (address in r2 offset 4) into r0

                "ldmia r0!, {r4-r11}\n"
                "msr msp, r0\n"

                :
                : [spoff] "i" (TCB_OFF_SP)
                : "r0","r2","memory"
                );

        first_switch = false;

    }else{
        __asm volatile (
                // save further registers
                "mrs r0, msp\n" //save msp to r0
                "stmdb r0!, {r4-r11}\n" // save r4-r11 to the stack (sp of current_task)
                :
                :
                : "r0","memory"
                );

        __asm volatile (
                //save msp to current_task->task_sp
                "ldr r1, =current_task\n" // ldr loads the address of the pointer to current_task to r0
                "ldr r1, [r1]\n" // ldr dereferences the pointer to the structure of current_task to r0
                "str r0, [r1, #%c[spoff]]\n" // with an offset of 4 (4 byte, including padding, in struct is task_sp) store the current msp in current_task->task_sp
                :
                : [spoff] "i" (TCB_OFF_SP)
                : "r0","r1","memory"
                );

        __asm volatile (
                // load the next_task->task_sp
                "ldr r2, =next_task\n" // ldr loads the address of next_task to r2
                "ldr r2, [r2]\n" // ldr dereferences the pointer to the structure of next_task to r2
                "ldr r0, [r2, #%c[spoff]]\n" // load the task_sp of next_task (address in r2 offset 4) into r0
                :
                : [spoff] "i" (TCB_OFF_SP)
                : "r0","r2","memory"
                );

        __asm volatile (
                // set register to next_task stack values and msp to next_task->task_sp
                "ldmia r0!, {r4-r11}\n" // load r4-r11 from the stack (sp of next_task)
                :
                :
                : "r0","memory"
                );

        __asm volatile(
                "msr msp, r0\n" // set msp to the value of next_task->task_sp
                :
                :
                : "r0","memory"
                );

      if (current_task->eTaskState == TaskState_Running)
      {
        current_task->eTaskState = TaskState_Ready;
      }
    }


    current_task = next_task;
    current_task->eTaskState = TaskState_Running;

    __asm volatile(
            "cpsie f\n" // enable interrupts again
            "bx lr\n"   // exit exception handler
            );
}


/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
    // no instrumentation in SysTick handler, as it is called very frequently

    HAL_IncTick();

    MilliTimer++; // Increment the millisecond timer

    // Process non-blocking delay timers; if any task was woken, reschedule
    if (delay_tick()) {
      scheduler_tick();
      return;
    }

    ms_ticks++;
    if (ms_ticks >= SCHEDULING_TIME_INTERVAL_IN_MS) {
      ms_ticks = 0;
      scheduler_tick();
    }


}

/******************************************************************************/
/* STM32L4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32l4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles EXTI line[9:5] interrupts.
  */
void EXTI9_5_IRQHandler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif

    HAL_GPIO_EXTI_IRQHandler(SPSGRF_915_GPIO3_EXTI5_Pin);
    HAL_GPIO_EXTI_IRQHandler(SPBTLE_RF_IRQ_EXTI6_Pin);
    HAL_GPIO_EXTI_IRQHandler(VL53L0X_GPIO1_EXTI7_Pin);
    HAL_GPIO_EXTI_IRQHandler(LSM3MDL_DRDY_EXTI8_Pin);

    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif

}

/**
  * @brief This function handles EXTI line[15:10] interrupts.
  */
void EXTI15_10_IRQHandler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif

    HAL_GPIO_EXTI_IRQHandler(LPS22HB_INT_DRDY_EXTI0_Pin);
    HAL_GPIO_EXTI_IRQHandler(LSM6DSL_INT1_EXTI11_Pin);
    HAL_GPIO_EXTI_IRQHandler(BUTTON_EXTI13_Pin);
    HAL_GPIO_EXTI_IRQHandler(ARD_D2_Pin);
    HAL_GPIO_EXTI_IRQHandler(HTS221_DRDY_EXTI15_Pin);

    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif

}

/* USER CODE BEGIN 1 */
/**
  * @brief This function handles DFSDM1 filter0 global interrupt.
  */
void DFSDM1_FLT0_IRQHandler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif

    HAL_DFSDM_IRQHandler(&hdfsdm1_filter0);

    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif
}

/**
  * @brief This function handles DMA1 channel4 global interrupt.
  */
void DMA1_Channel4_IRQHandler(void)
{
    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordEnterISR();
    #endif

    HAL_DMA_IRQHandler(&hdma_dfsdm1_flt0);

    #if ENABLE_LOGGING_IN_ISR
        SEGGER_SYSVIEW_RecordExitISR();
    #endif
}

/**
  * @brief This function handles EXTI line1 interrupt.
  */
void EXTI1_IRQHandler(void)
{
    /* USER CODE BEGIN EXTI1_IRQn 0 */

    /* USER CODE END EXTI1_IRQn 0 */
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_1);
    /* USER CODE BEGIN EXTI1_IRQn 1 */

    /* USER CODE END EXTI1_IRQn 1 */
}


/**
  * @brief This function handles SPI3 global interrupt.
  */
void SPI3_IRQHandler(void) {
    /* USER CODE BEGIN SPI3_IRQn 0 */

    /* USER CODE END SPI3_IRQn 0 */
    HAL_SPI_IRQHandler(&hspi);
    /* USER CODE BEGIN SPI3_IRQn 1 */
}



/* USER CODE END 1 */
