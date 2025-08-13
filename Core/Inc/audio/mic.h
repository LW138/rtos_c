//
// Created by luca on 08.08.25.
//

#ifndef RTOS_MIC_H
#define RTOS_MIC_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_dfsdm.h"
#include <stdint.h>
#include <stddef.h>

#define SUCCESS MQTTCLIENT_SUCCESS
#include "MQTTClient.h"
#undef SUCCESS

typedef enum {
    MIC_INIT_UNINITIALIZED = 0,
    MIC_INIT_INITIALIZING,
    MIC_INIT_READY,
    MIC_INIT_ERROR
} mic_init_state_t;


mic_init_state_t mic_start(void);
int16_t sat16_shift(int32_t x);
int16_t highpass(int16_t x);
void HAL_DFSDM_FilterRegConvCpltCallback(DFSDM_Filter_HandleTypeDef *h);
void HAL_DFSDM_FilterRegConvHalfCpltCallback(DFSDM_Filter_HandleTypeDef *h);
void init_mic_semaphore(void);
void init_audio_semaphore(void);
void mic_read();
void audio_threshold_check();
void change_audio_threshold(MessageData* data);
void send_threshold_to_mqtt(MessageData* data) ;


#endif //RTOS_MIC_H
