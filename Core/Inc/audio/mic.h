/**
 * @file mic.h
 * @brief Microphone and audio processing: highpass, saturation, semaphore and threshold checking.
 *
 * Provides functions for processing microphone data, initializing semaphores and performing threshold checks.
 */

#ifndef RTOS_MIC_H
#define RTOS_MIC_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_dfsdm.h"
#include <stdint.h>
#include <stddef.h>
#include "config/conf.h"

#define SUCCESS MQTTCLIENT_SUCCESS
#include "MQTTClient.h"
#undef SUCCESS

typedef enum {
    MIC_INIT_UNINITIALIZED = 0,
    MIC_INIT_INITIALIZING,
    MIC_INIT_READY,
    MIC_INIT_ERROR
} mic_init_state_t;

#if ENABLE_LOGGING_IN_AUDIO_PROCESSING
#define AUDIO_LOGF(fmt, ...) SEGGER_SYSVIEW_PrintfHost("[MIC] " fmt, ##__VA_ARGS__)
#else
#define AUDIO_LOGF(fmt, ...) do {} while (0)
#endif

/**
 * @brief Saturates a 32-bit value and shifts it to 16 bits.
 * @param x 32-bit value
 * @return 16-bit value (saturated and shifted)
 */
int16_t sat16_shift(int32_t x);

/**
 * @brief Simple highpass filtering of an audio sample.
 * @param x input sample
 * @return filtered sample
 */
int16_t highpass(int16_t x);

/**
 * @brief Callback for complete DFSDM filter conversion (DMA).
 * @param h handle of the DFSDM filter
 */
void HAL_DFSDM_FilterRegConvCpltCallback(DFSDM_Filter_HandleTypeDef *h);

/**
 * @brief Callback for half DFSDM filter conversion (DMA).
 * @param h handle of the DFSDM filter
 */
void HAL_DFSDM_FilterRegConvHalfCpltCallback(DFSDM_Filter_HandleTypeDef *h);

/**
 * @brief Initializes the semaphore for the microphone.
 */
void init_mic_semaphore(void);

/**
 * @brief Initializes the semaphore for the audio subsystem.
 */
void init_audio_semaphore(void);

/**
 * @brief Initializes the semaphore for sending audio data.
 */
void init_send_semaphore(void);

/**
 * @brief Reads and processes microphone data (DFSDM, DMA, PCM).
 */
void mic_read();

/**
 * @brief task to send audio peak values to MQTT.
 */
void send_audio_peak();

/**
 * @brief Checks if the audio threshold has been exceeded.
 */
void audio_threshold_check();

/**
 * @brief Callback function for changing the audio threshold via MQTT.
 */
void change_audio_threshold(MessageData* data);

/**
 * @brief Sends the current audio threshold to MQTT.
 */
void send_threshold_to_mqtt(MessageData* data);


#endif //RTOS_MIC_H
