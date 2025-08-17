/**
* @file    mic.h
 * @brief   Configuration and definitions for the microphone subsystem.
 * @details This file contains the initialization state, logging macros, and function prototypes
 *          for handling microphone data processing, audio threshold checks, and MQTT communication.
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
 *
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
 * @brief Calculates the smoothed root mean square (RMS) value of an audio buffer.
 * @param buf Pointer to the audio buffer containing 16-bit samples.
 * @param n Number of samples in the buffer.
 * @return Smoothed RMS value as a 32-bit unsigned integer.
 */
static uint32_t calc_rms_and_print(const int16_t *buf, size_t n);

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
 * @brief Reads and processes microphone data (DFSDM, DMA, PCM).
 */
void mic_read();

/**
 * @brief Checks if the audio threshold has been exceeded.
 */
void audio_threshold_check();

/**
 * @brief Converts a string to an integer.
 * @param input Pointer to the input string.
 * @param outValue Pointer to store the converted integer value.
 * @return 0 on success, negative error code on failure.
 */
int convert_to_int(const char *input, int *outValue);

/**
 * @brief Callback function for changing the audio threshold via MQTT.
 */
void change_audio_threshold(MessageData* data);

/**
 * @brief Sends the current audio threshold to MQTT.
 */
void send_threshold_to_mqtt(MessageData* data);

/**
 * @brief Sends the current audio status to MQTT.
 * @param input status message to send
 */
void send_status_to_mqtt(const char *input);


#endif //RTOS_MIC_H
