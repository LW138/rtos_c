//
// Created by luca on 09.08.25.
//

#ifndef RTOS_AUDIO_H
#define RTOS_AUDIO_H

#include "stm32l4xx_hal.h"

#define DFSDM_FRAME 256

extern DFSDM_Filter_HandleTypeDef hdfsdm1_filter0;
extern DFSDM_Channel_HandleTypeDef hdfsdm1_channel2;
extern DMA_HandleTypeDef hdma_dfsdm1_flt0;

static int MX_DFSDM1_Init(void);
int init_audio(void);

#endif //RTOS_AUDIO_H
