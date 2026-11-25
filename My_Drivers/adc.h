#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "register_defs.h"
#include "utils.h"

// TODO: Remove this include
#include "stm32f1xx_hal.h"

#define ADC_SQR_MASK  (0x1FU)
#define ADC_SMPR_MASK (3U)

typedef struct
{
    uint8_t data_alignment;         // Alignment: Right or left
    uint8_t scan_mode;              // Scan mmode: 0 disable, 1 enable
    uint8_t continuous_mode;        // Continuous mode: 0 single conversion, 1 continuous mode
    uint8_t num_rank_continous;     // The number of ranks that will be converted within the regular group sequencer
    uint8_t discontinuous_mode;     // Discontinuous mode: 0 = Disabled, 1 = Enabled
    uint8_t num_rank_discontinuous; // The number of discontinuous conversions
} st_adc_config_t;

typedef struct
{
    uint8_t  channel;       // Channel to confiure into ADC regular group
    uint8_t  rank;          // Rank in the regular group (1 to 16 ranks)
    uint32_t sampling_time; // Spaling time to set the selected channel
} st_adc_channel_config_t;

typedef struct
{
    st_adc_def_t   *p_adc;        // Register base address
    st_adc_config_t p_adc_config; // ADC configuration
} st_adc_handle_t;

/** 
  * @brief parameters for SR register
  */
typedef enum
{
    ADC_SR_EOC_MASK   = (0x1U << 1), // End of conversion
    ADC_SR_JEOC_MASK  = (0x1U << 2), // Injected channel end of conversion
    ADC_SR_JSTRT_MASK = (0x1U << 3), // Injected channel Start flag
    ADC_SR_STRT_MASK  = (0x1U << 4), // Regular channel Start flag
} e_adc_sr_mark_t;

/** 
  * @brief parameters for CR1 register
  */
typedef enum
{
    ADC_CR1_SCAN_MODE    = (0x1U << 8),  // Scan mode enabled
    ADC_CR1_DISCEN_MASK  = (0x1U << 11), // Discontinuous mode on regular channels enabled
    ADC_CR1_DISCNUM_MASK = (0x7U << 13), // 8 channels discontinuous mode
} e_adc_cr1_mark_t;

/** 
  * @brief parameters for CR2 register
  */
typedef enum
{
    ADC_CR2_ADON_ON        = (0x1U << 0),  // On the A/D converter
    ADC_CR2_CONT_MODE      = (0x1U << 1),  // Continuous conversion mode
    ADC_CR2_CAL_MASK       = (0x1U << 2),  // Enable calibration
    ADC_CR2_RSTCAL_MASK    = (0x1U << 3),  // Reset calibration
    ADC_CR2_ALIGN_MASK     = (0x1U << 11), // data algigment
    ADC_CR2_EXTSEL_SWSTART = (0x7U << 17), // SWSTART
    ADC_CR2_EXTTRIG_ENABLE = (0x1U << 20), // Conversion on external event enabled
    ADC_CR2_SWSTART_MASK   = (0x1U << 22), // Start conversion of regular channels
} e_adc_cr2_mark_t;

/** 
  * @brief parameters for SMPRx
  */
typedef enum
{
    ADC_SMPR_15   = (0x0U), // 1.5 cycles
    ADC_SMPR_75   = (0x1U), // 7.5 cycles
    ADC_SMPR_135  = (0x2U), // 13.5 cycles
    ADC_SMPR_285  = (0x3U), // 28.5 cycles
    ADC_SMPR_415  = (0x4U), // 41.5 cycles
    ADC_SMPR_555  = (0x5U), // 55.5 cycles
    ADC_SMPR_715  = (0x6U), // 71.5 cycles
    ADC_SMPR_2395 = (0x7U), // 239.5 cycles
} e_adc_smpr_mark_t;

e_error_code_t adc_init(st_adc_handle_t *handle);
e_error_code_t adc_deinit(st_adc_handle_t *handle);

/* Blocking mode: Polling */
e_error_code_t adc_start(st_adc_handle_t *handle);
e_error_code_t adc_stop(st_adc_handle_t *handle);
e_error_code_t adc_wait_conversion(st_adc_handle_t *handle, uint32_t timeout);
e_error_code_t adc_stop_conversion(st_adc_handle_t *handle);

uint32_t       adc_get_value(st_adc_handle_t *handle);
e_error_code_t adc_read_data(st_adc_handle_t *handle, uint16_t *data, uint32_t timeout);
e_error_code_t adc_config_channel(st_adc_handle_t *handle, st_adc_channel_config_t *config);
