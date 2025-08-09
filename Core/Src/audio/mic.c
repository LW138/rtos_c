#include "audio/mic.h"
#include "audio/audio.h"
#include "stm32l4xx_hal.h"
#include "SEGGER_SYSVIEW.h"

// DFSDM handles for microphone
extern DFSDM_Filter_HandleTypeDef hdfsdm1_filter0;

#define DFSDM_FRAME 256

extern int32_t dfsdm_buf[DFSDM_FRAME];  // DMA Ziel (24-bit in 32-bit)
static int16_t pcm_buf[DFSDM_FRAME];
static uint32_t rms_smooth = 0;

static void calc_rms_and_print(const int16_t *buf, size_t n)
{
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

mic_init_state_t mic_start(void) {
    HAL_StatusTypeDef status = HAL_DFSDM_FilterConfigRegChannel(&hdfsdm1_filter0, DFSDM_CHANNEL_2, DFSDM_CONTINUOUS_CONV_ON);
    if (status != HAL_OK) {
        SEGGER_SYSVIEW_PrintfHost("DFSDM Filter Channel Config Error: %d", status);
        return MIC_INIT_ERROR;
    }

    status = HAL_DFSDM_FilterRegularStart_DMA(&hdfsdm1_filter0, (int32_t*)dfsdm_buf, DFSDM_FRAME);
    if( status != HAL_OK) {
        SEGGER_SYSVIEW_PrintfHost("DFSDM Filter Regular Start DMA Error: %d", status);
        return MIC_INIT_ERROR;
    }

    return MIC_INIT_READY;
}

void HAL_DFSDM_FilterRegConvHalfCpltCallback(DFSDM_Filter_HandleTypeDef *h)
{
    for (size_t i = 0; i < DFSDM_FRAME/2; i++) {
        int16_t s = sat16_shift(dfsdm_buf[i]);   // >>8 skaliert
        s = highpass(s);                         // DC-Offset weg
        pcm_buf[i] = s;
    }
    calc_rms_and_print(&pcm_buf[0], DFSDM_FRAME/2);
}

void HAL_DFSDM_FilterRegConvCpltCallback(DFSDM_Filter_HandleTypeDef *h)
{
    for (size_t i = 0; i < DFSDM_FRAME/2; i++) {
        int16_t s = sat16_shift(dfsdm_buf[DFSDM_FRAME/2 + i]);
        s = highpass(s);
        pcm_buf[DFSDM_FRAME/2 + i] = s;
    }
    calc_rms_and_print(&pcm_buf[DFSDM_FRAME/2], DFSDM_FRAME/2);
}