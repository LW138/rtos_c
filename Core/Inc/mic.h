//
// Created by luca on 08.08.25.
//

#ifndef RTOS_MIC_H
#define RTOS_MIC_H

#include "stm32l4xx_hal.h"

#include "stm32l4xx_hal_dfsdm.h"
#include <stdint.h>
#include <stddef.h>
 // spezieller DFSDM-Header

#define MIC_SAMPLE_RATE_HZ 16000u
#define MIC_BITS_PER_SAMPLE 16u
#define MIC_FRAME_SAMPLES 512u



typedef void (*mic_pcm_callback_t)(const int16_t* pcm, size_t count);

void audio_init();
void mic_init(mic_pcm_callback_t cb);
void mic_start(void);
void mic_stop(void);
void HAL_DFSDM_FilterRegConvCpltCallback(DFSDM_Filter_HandleTypeDef *h);


#endif //RTOS_MIC_H
