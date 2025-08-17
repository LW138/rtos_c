/**
* @file    mic.c
 * @brief   Microphone reading and audio processing functions
 * @ingroup Audio
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

#include "audio/mic.h"
#include <stdlib.h>
#include <string.h>
#include "audio/audio.h"
#include "stm32l4xx_hal.h"
#include "SEGGER_SYSVIEW.h"
#include "ipc/message_queue.h"
#include "scheduling/sched.h"
#include "sync/semaphore.h"

#define SUCCESS MQTTCLIENT_SUCCESS
#include "MQTTClient.h"
#include "mqtt/mqtt.h"
#undef SUCCESS

// DFSDM handles for microphone
extern DFSDM_Filter_HandleTypeDef hdfsdm1_filter0;
// all message queues used in the audio processing
extern MessageQueue_t audio_queue;
extern MessageQueue_t send_peak_queue;
extern MessageQueue_t send_threshold_queue;
extern MessageQueue_t send_status_queue;
// MQTT client instance
extern MQTTClient client;

#define DFSDM_FRAME 256

// Buffer for raw microphone data (24-bit samples from DFSDM)
extern int32_t dfsdm_buf[DFSDM_FRAME];
// Buffer for processed PCM data (16-bit samples)
static int16_t pcm_buf[DFSDM_FRAME];

// Audio threshold for peak detection
int threshold = 750;

// Semaphores for synchronizing microphone and audio processing tasks
Semaphore_t mic_sem;
Semaphore_t audio_sem;

// Calculates the smoothed root mean square (RMS) value of an audio buffer
static uint32_t calc_rms_and_print(const int16_t *buf, size_t n)
{
    uint32_t rms_smooth = 0;
    uint64_t acc = 0;
    // Accumulate sum of squares
    for (size_t i = 0; i < n; i++) {
        int32_t s = buf[i];
        acc += (uint64_t)(s * s);
    }
    uint32_t mean = (uint32_t)(acc / n);

    // Calculate integer square root
    uint32_t x = mean, r = 0;
    for (int i = 15; i >= 0; i--) {
        uint32_t t = (r << (i + 1)) + (1u << (2 * i));
        if (x >= t) { x -= t; r |= 1u << i; }
    }

    // Apply smoothing (alpha = 0.9)
    rms_smooth = (rms_smooth * 9 + r) / 10;

    AUDIO_LOGF("RMS: %u calculated from Mic Input Buffer", (unsigned long)rms_smooth);
    return rms_smooth;
}

// Scales a 24-bit signed integer to 16-bit and saturates the result
int16_t sat16_shift(int32_t x) {
    x >>= 8; // Scale down to 16-bit
    if (x >  32767) x =  32767;
    if (x < -32768) x = -32768;
    return (int16_t)x;
}

// Applies a simple high-pass filter to the input sample
int16_t highpass(int16_t x) {
    static int32_t y1 = 0;
    static int16_t x1 = 0;
    const int32_t a = 32700; // ~0.998 in Q15 format
    int32_t y = y1 + (int32_t)x - (int32_t)x1;
    y = (a * y) >> 15;
    x1 = x;
    y1 = y;
    return (int16_t)y;
}

void HAL_DFSDM_FilterRegConvHalfCpltCallback(DFSDM_Filter_HandleTypeDef *h)
{
    // leave empty to ignore half-DMA callback
}

void HAL_DFSDM_FilterRegConvCpltCallback(DFSDM_Filter_HandleTypeDef *h)
{
    // release the mic semaphore to signal that the DFSDM buffer is full
    // and the mic_read task can start processing the data
    if (release_semaphore(&mic_sem) == SEMAPHORE_ACCESS_GRANTED) {
        // AUDIO_LOGF("DFSM Buffer is full, start processing!");
    } else {
        send_status_to_mqtt("DFSM Buffer is full, but semaphore release failed!");
        AUDIO_LOGF("DFSM Buffer is full, but semaphore release failed!");
    }
}

// Initializes the semaphores for microphone processing
// The mic semaphore is taken initially to block the mic_read task until the first DFSDM
void init_mic_semaphore(void) {
    create_semaphore(&mic_sem);
    take_semaphore(&mic_sem);
}

// Initializes the semaphore for the audio subsystem
// The audio semaphore is taken initially to block the audio_threshold_check task until the first mic_read
void init_audio_semaphore(void) {
    create_semaphore(&audio_sem);
    take_semaphore(&audio_sem);
}


void mic_read()
{
    while (1) {
        // Wait for the mic semaphore to be released by the DFSDM filter callback
        Semaphore_AccessStatus_t status = acquire_semaphore_blocking(&mic_sem, current_task);

        if (status == SEMAPHORE_ACCESS_GRANTED) {
            AUDIO_LOGF("DFSM Buffer is full, start processing!");

            // Process the DFSDM buffer
            for (size_t i = 0; i < DFSDM_FRAME; i++) {
                int16_t s = sat16_shift(dfsdm_buf[i]);   // >>8 scaled
                s = highpass(s);
                pcm_buf[i] = s;
            }
            // Calculate RMS and send to audio queue
            uint32_t rms = 0;
            rms = calc_rms_and_print(&pcm_buf[0], DFSDM_FRAME);

            if (send_to_message_queue(&audio_queue, &rms, sizeof(rms)) == 0) {
                // Release the audio semaphore to signal that new audio data is available
                release_semaphore(&audio_sem);
            } else {
                send_status_to_mqtt("Producer Queue full, could not sent\n");
                AUDIO_LOGF("Producer Queue full, could not sent\n");
                release_semaphore(&audio_sem);
            }
            // Take the mic semaphore again to wait for the next DFSDM buffer
            take_semaphore(&mic_sem);
            scheduler_tick();
        }
    }
}

void audio_threshold_check() {
    uint32_t value = 0;
    while (1)
    {
        // Wait for the audio semaphore to be released by the mic_read task
        Semaphore_AccessStatus_t status = acquire_semaphore_blocking(&audio_sem, current_task);

        if (status == SEMAPHORE_ACCESS_GRANTED)
        {
            while (receive_from_message_queue(&audio_queue, &value, sizeof(value)) == 0) {
                // check if the value exceeds the threshold
                if (value > threshold)
                {
                    // Send the value to the send_peak_queue if it exceeds the threshold
                    if (send_to_message_queue(&send_peak_queue, &value, sizeof(value)) == 0) {
                    } else {
                        send_status_to_mqtt("Send Peak Queue full, could not sent\n");
                        AUDIO_LOGF("Send Peak Queue full, could not sent\n");
                    }
                    AUDIO_LOGF("Audio Threshold exceeded: %d\n", value);
                } else
                {
                //    AUDIO_LOGF("Audio Threshold not exceeded: %d\n", value);
                }
            }
            // take the audio semaphore again to wait for the next mic_read
            take_semaphore(&audio_sem);
            scheduler_tick();
        }

    }
}

int convert_to_int(const char *input, int *outValue) {
    char *endptr;
    long val;

    // Check for null pointers
    if (input == NULL || outValue == NULL) {
        return -1;
    }

    // Skip leading whitespace
    while (*input == ' ' || *input == '\t') {
        input++;
    }

    // Reject negative numbers
    if (*input == '-') {
        return -2;
    }

    // Convert string to long integer
    val = strtol(input, &endptr, 10);

    // Check if no digits were found
    if (endptr == input) {
        return -3;
    }

    // Check for invalid trailing characters
    while (*endptr != '\0') {
        if (*endptr != ' ' && *endptr != '\t' && *endptr != '\n' && *endptr != '\r') {
            return -4;
        }
        endptr++;
    }

    // Store result as int
    *outValue = (int)val;
    return 0; // OK
}

// Callback function to change the audio threshold via MQTT
void change_audio_threshold(MessageData* data) {
    int new_threshold = 0;

    char payloadBuf[256];

    // Ensure the payload is null-terminated and fits in the buffer
    int payloadLen = (data->message->payloadlen < sizeof(payloadBuf) - 1) ? data->message->payloadlen : sizeof(payloadBuf) - 1;
    memcpy(payloadBuf, data->message->payload, payloadLen);
    payloadBuf[payloadLen] = '\0';

    AUDIO_LOGF("Payload: %s", payloadBuf);

    // Convert the payload to an integer
    if (convert_to_int(payloadBuf, &new_threshold) == 0) {
        AUDIO_LOGF("New Audio Threshold: %d", new_threshold);
    } else {
        AUDIO_LOGF("Error while converting Audio Thresholds");
        return;
    }

    // Change the threshold if the new value is valid
    if (new_threshold >= 0) {
        threshold = new_threshold;
        AUDIO_LOGF("Audio Threshold changed: %d\n", threshold);
    } else {
        AUDIO_LOGF("Invalid Audio Threshold: %d\n", new_threshold);
    }
}

void send_threshold_to_mqtt(MessageData* data) {
    // Send the current audio threshold to MQTT
    uint32_t value = threshold;
    if (send_to_message_queue(&send_threshold_queue, &value, sizeof(value)) == 0) {
    } else {
        send_status_to_mqtt("Send Threshold Queue full, could not sent\n");
        AUDIO_LOGF("Send Threshold Queue full, could not sent\n");
    }
    AUDIO_LOGF("Audio Threshold send.");
}

void send_status_to_mqtt(const char *input) {
    // Send the current audio status to MQTT
    if (send_to_message_queue(&send_status_queue, &input, sizeof(input)) == 0) {
    } else {
        AUDIO_LOGF("Send Status Queue full, could not sent\n");
    }
    AUDIO_LOGF("Audio Status send.");
}
