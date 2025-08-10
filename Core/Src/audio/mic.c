#include "audio/mic.h"
#include "audio/audio.h"
#include "stm32l4xx_hal.h"
#include "SEGGER_SYSVIEW.h"
#include "ipc/message_queue.h"
#include "scheduling/sched.h"
#include "sync/semaphore.h"

// DFSDM handles for microphone
extern DFSDM_Filter_HandleTypeDef hdfsdm1_filter0;
extern MessageQueue_t message_queue;

#define DFSDM_FRAME 256
#define THRESHOLD 750

extern int32_t dfsdm_buf[DFSDM_FRAME];  // DMA Ziel (24-bit in 32-bit)
static int16_t pcm_buf[DFSDM_FRAME];

Semaphore_t mic_sem;
Semaphore_t audio_sem;

static uint32_t calc_rms_and_print(const int16_t *buf, size_t n)
{
    uint32_t rms_smooth = 0;
    uint64_t acc = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t s = buf[i];
        acc += (uint64_t)(s * s);
    }
    uint32_t mean = (uint32_t)(acc / n);

    // Integer sqrt
    uint32_t x = mean, r = 0;
    for (int i = 15; i >= 0; i--) {
        uint32_t t = (r << (i + 1)) + (1u << (2 * i));
        if (x >= t) { x -= t; r |= 1u << i; }
    }

    // Glätten (alpha = 0.9)
    rms_smooth = (rms_smooth * 9 + r) / 10;

    SEGGER_SYSVIEW_PrintfHost("RMS: %lu", (unsigned long)rms_smooth);
    return rms_smooth;
}

int16_t sat16_shift(int32_t x) {
    x >>= 8; // skaliert 24-Bit auf 16-Bit
    if (x >  32767) x =  32767;
    if (x < -32768) x = -32768;
    return (int16_t)x;
}

int16_t highpass(int16_t x) {
    static int32_t y1 = 0;
    static int16_t x1 = 0;
    const int32_t a = 32700; // ~0.998 in Q15
    int32_t y = y1 + (int32_t)x - (int32_t)x1;
    y = (a * y) >> 15;
    x1 = x;
    y1 = y;
    return (int16_t)y;
}

void HAL_DFSDM_FilterRegConvHalfCpltCallback(DFSDM_Filter_HandleTypeDef *h)
{
    // leer lassen: Halb-DMA-Callback wird ignoriert
}

void HAL_DFSDM_FilterRegConvCpltCallback(DFSDM_Filter_HandleTypeDef *h)
{
    // for (size_t i = 0; i < DFSDM_FRAME/2; i++) {
    //     int16_t s = sat16_shift(dfsdm_buf[DFSDM_FRAME/2 + i]);
    //     s = highpass(s);
    //     pcm_buf[DFSDM_FRAME/2 + i] = s;
    // }
    // calc_rms_and_print(&pcm_buf[DFSDM_FRAME/2], DFSDM_FRAME/2);
    release_semaphore(&mic_sem);
}

void init_mic_semaphore(void) {
    create_semaphore(&mic_sem);
    take_semaphore(&mic_sem);
}

void init_audio_semaphore(void) {
    create_semaphore(&audio_sem);
    take_semaphore(&audio_sem);
}

void mic_read()
{
    while (1) {
        Semaphore_AccessStatus_t status = acquire_semaphore_blocking(&mic_sem, current_task);

        if (status == SEMAPHORE_ACCESS_GRANTED) {
            SEGGER_SYSVIEW_PrintfHost("buffer full\r\n");

            for (size_t i = 0; i < DFSDM_FRAME; i++) {
                int16_t s = sat16_shift(dfsdm_buf[i]);   // >>8 skaliert
                s = highpass(s);                         // DC-Offset weg
                pcm_buf[i] = s;
            }
            uint32_t rms = 0;
            rms = calc_rms_and_print(&pcm_buf[0], DFSDM_FRAME);

            if (send_to_message_queue(&message_queue, &rms, sizeof(rms)) == 0) {
                //SEGGER_SYSVIEW_PrintfHost("Producer gesendet");
                release_semaphore(&audio_sem);
            } else {
                SEGGER_SYSVIEW_PrintfHost("Producer Queue voll, konnte nicht senden\n");
            }
            take_semaphore(&mic_sem);
            scheduler_tick();
        } else {
            scheduler_tick();
        }
    }
}

void audio_threshold_check() {
    uint32_t value = 0;
    while (1)
    {
        Semaphore_AccessStatus_t status = acquire_semaphore_blocking(&audio_sem, current_task);

        if (status == SEMAPHORE_ACCESS_GRANTED)
        {
            //SEGGER_SYSVIEW_PrintfHost("Audio Threshold");
            if (receive_from_message_queue(&message_queue, &value, sizeof(value)) == 0) {
                //SEGGER_SYSVIEW_PrintfHost("Consumer: empfangen %d\n", value);
                if (value > THRESHOLD)
                {
                    SEGGER_SYSVIEW_PrintfHost("Audio Threshold ueberschritten: %d\n", value);
                } else
                {
                    SEGGER_SYSVIEW_PrintfHost("Audio Threshold nicht ueberschritten: %d\n", value);
                }
            } else {
                //SEGGER_SYSVIEW_PrintfHost("Consumer: Keine Nachricht in der Queue\n");
            }
            take_semaphore(&audio_sem);
            scheduler_tick();
        } else
        {
            scheduler_tick();
        }

    }
}
