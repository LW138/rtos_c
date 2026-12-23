/**
* @file    audio.c
 * @brief   DFSDM audio input initialization and configuration
 * @ingroup Audio
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

#include "audio/audio.h"
#include "SEGGER_SYSVIEW.h"

DFSDM_Channel_HandleTypeDef hdfsdm1_channel2;
DFSDM_Filter_HandleTypeDef hdfsdm1_filter0;
DMA_HandleTypeDef hdma_dfsdm1_flt0;

static int MX_DFSDM1_Init(void) {
    // Set the variables for the DFSDM1 filter
    hdfsdm1_filter0.Instance = DFSDM1_Filter0;
    hdfsdm1_filter0.Init.RegularParam.Trigger = DFSDM_FILTER_SW_TRIGGER;
    hdfsdm1_filter0.Init.RegularParam.FastMode = DISABLE;
    hdfsdm1_filter0.Init.RegularParam.DmaMode = ENABLE;
    hdfsdm1_filter0.Init.FilterParam.SincOrder = DFSDM_FILTER_SINC3_ORDER;
    hdfsdm1_filter0.Init.FilterParam.Oversampling = 128;
    hdfsdm1_filter0.Init.FilterParam.IntOversampling = 1;

    // Initialize the DFSDM1 filter
    if (HAL_DFSDM_FilterInit(&hdfsdm1_filter0) != HAL_OK){
        return -1;
    }

    // Set the variables for the DFSDM1 channel
    hdfsdm1_channel2.Instance = DFSDM1_Channel2;
    hdfsdm1_channel2.Init.OutputClock.Activation = ENABLE;
    hdfsdm1_channel2.Init.OutputClock.Selection = DFSDM_CHANNEL_OUTPUT_CLOCK_SYSTEM;
    hdfsdm1_channel2.Init.OutputClock.Divider = 40;
    hdfsdm1_channel2.Init.Input.Multiplexer = DFSDM_CHANNEL_EXTERNAL_INPUTS;
    hdfsdm1_channel2.Init.Input.DataPacking = DFSDM_CHANNEL_STANDARD_MODE;
    hdfsdm1_channel2.Init.Input.Pins = DFSDM_CHANNEL_SAME_CHANNEL_PINS;
    hdfsdm1_channel2.Init.SerialInterface.Type = DFSDM_CHANNEL_SPI_RISING;
    hdfsdm1_channel2.Init.SerialInterface.SpiClock = DFSDM_CHANNEL_SPI_CLOCK_INTERNAL;
    hdfsdm1_channel2.Init.Awd.FilterOrder = DFSDM_CHANNEL_SINC3_ORDER;
    hdfsdm1_channel2.Init.Awd.Oversampling = 1;
    hdfsdm1_channel2.Init.Offset = 0;
    hdfsdm1_channel2.Init.RightBitShift = 0x00;

    // Initialize the DFSDM1 channel
    if (HAL_DFSDM_ChannelInit(&hdfsdm1_channel2) != HAL_OK){
        return -1;
    }

    // Configure the DFSDM1 filter to use the channel
    if (HAL_DFSDM_FilterConfigRegChannel(&hdfsdm1_filter0, DFSDM_CHANNEL_2, DFSDM_CONTINUOUS_CONV_ON) != HAL_OK){
        return -1;
    }

    return 0;
}

// DMA buffer for DFSDM filter conversions
int32_t dfsdm_buf[DFSDM_FRAME]; // adjust size as needed

int init_audio(void) {
    // Initialize the DFSDM1 peripheral

    if (MX_DFSDM1_Init() != 0) {
        SEGGER_SYSVIEW_PrintfHost("DFSDM1 Initialization failed");
        return -1;
    }
    // Start DFSDM regular conversion with DMA
    if (HAL_DFSDM_FilterRegularStart_DMA(&hdfsdm1_filter0, dfsdm_buf, 256) != HAL_OK) {
        SEGGER_SYSVIEW_PrintfHost("DFSDM Filter DMA Start failed");
        return -1;
    }
    // Enable DMA half and transfer complete interrupts
    __HAL_DMA_ENABLE_IT(hdfsdm1_filter0.hdmaReg, DMA_IT_HT | DMA_IT_TC);
    return 0;
}