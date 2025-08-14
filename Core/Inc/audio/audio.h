/**
 * @file audio.h
 * @brief Initialization and definitions for the audio subsystem (DFSDM, DMA, Filter, Channel).
 *
 * Provides functions and handles to configure and initialize the audio hardware.
 */

#ifndef RTOS_AUDIO_H
#define RTOS_AUDIO_H

#include "stm32l4xx_hal.h"

/**
 * @def DFSDM_FRAME
 * @brief Number of samples per frame for DFSDM audio processing.
 */
#define DFSDM_FRAME 256

/**
 * @brief Handle for DFSDM Filter 0.
 */
extern DFSDM_Filter_HandleTypeDef hdfsdm1_filter0;
/**
 * @brief Handle for DFSDM Channel 2.
 */
extern DFSDM_Channel_HandleTypeDef hdfsdm1_channel2;
/**
 * @brief Handle for DMA of the DFSDM filter.
 */
extern DMA_HandleTypeDef hdma_dfsdm1_flt0;

/**
 * @brief Initializes the DFSDM1 hardware (filter and channel).
 * @return 0 on success, -1 on error.
 */
static int MX_DFSDM1_Init(void);

/**
 * @brief Initializes the audio subsystem.
 * @return 0 on success, -1 on error.
 */
int init_audio(void);

#endif //RTOS_AUDIO_H
