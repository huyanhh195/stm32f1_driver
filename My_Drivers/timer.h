#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "register_defs.h"
#include "utils.h"

// TODO: Remove this include
#include "stm32f1xx_hal.h"

#define TIMER_COUNTER_MODE_MASK
#define TIMER_OC_MODE_MASK (0x1U)

#define TIMER_CHANNEL_1 (0)  // position bit timer channel 1
#define TIMER_CHANNEL_2 (4)  // position bit timer channel 2
#define TIMER_CHANNEL_3 (8)  // position bit timer channel 3
#define TIMER_CHANNEL_4 (12) // position bit timer channel 4

/** 
  * @brief Timer base configuration struct 
  */
typedef struct
{
    uint16_t prescaler;      // timer prescaler value (0x0000 to 0xFFFF)
    uint16_t period;         // timer period value (0x0000 to 0xFFFF)
    uint8_t  counter_mode;   // timer counter mode: edge-aligend, center-aligned
    uint8_t  direction;      // timer counter direction: up or down
    uint8_t  clock_devision; // timer clock devision: 1, 2, 4
} st_timer_base_config_t;

/** 
  * @brief Timer status parameters
  */
typedef enum
{
    TIMER_STATUS_RESET  = 0, // Timer not yet initialized or disabled
    TIMER_STATUS_READY  = 1, // Timer initialized
    TIMER_STATUS_BUSY   = 2, // Timer is running
    TIMER_STATUS_TIMOUT = 3, // Timer timeout
    TIMER_STATUS_ERROR  = 4  // Timer error
} e_timer_status_t;

/** 
  * @brief Timer error code parameters
  */
typedef enum
{
    TIMER_OK      = 0, // Time is OK
    TIMER_ERROR   = 1, // Timer error
    TIMER_TIMEOUT = 2  // Timer timeout
} e_timer_error_t;

/** 
  * @brief parameters for CR1 register
  */
typedef enum
{
    TIMER_CR1_CEN_MASK      = 0x1U,       // Counter enabled
    TIMER_CR1_DIR_DOWN_MASK = 0x1U << 4,  // Counter used as downcounter
    TIMER_CR1_CMS_EA_MASK   = 0x00U << 5, // Edge-aligned mode
    TIMER_CR1_CMS_CA1_MASK  = 0x1U << 5,  // Center-aligned mode 1
    TIMER_CR1_CMS_CA2_MASK  = 0x2U << 5,  // Center-aligned mode 2
    TIMER_CR1_CMS_CA3_MASK  = 0x3U << 5,  // Center-aligned mode 3
    TIMER_CR1_CKD_DIV1_MASK = 0x00U << 8, // Clock division: t_DTS = tck_int
    TIMER_CR1_CKD_DIV2_MASK = 0x1U << 8,  // Clock division: t_DTS = 2 * tck_int
    TIMER_CR1_CKD_DIV4_MASK = 0x2U << 8   // Clock division: t_DTS = 4 * tck_int
} e_timer_cr1_mask_t;

/** 
  * @brief Parameter for SR register
  */
typedef enum
{
    TIMER_SR_UIF_MASK = 0x01U // Update interrrupt flag
} e_timer_sr_mask_t;

/** 
  * @brief Parameter for EGR register
  */
typedef enum
{
    TIMER_EGR_UG_MASK = 0x01U // Update generation
} e_timer_egr_mask_t;

typedef struct
{
    st_timer_def_t        *p_timer;           // Register base address
    st_timer_base_config_t timer_base_config; // Timer base parameters
    e_timer_status_t       status;            // Status of the timer
    // void (*func_cb)(void);                    // Function callback
} st_timer_handle_t;

e_error_code_t timer_base_init(st_timer_handle_t *timer_handle);
e_error_code_t timer_base_deinit(st_timer_handle_t *timer_handle);

/* Timer Base functions */
e_error_code_t timer_base_start(st_timer_handle_t *timer_handle);
e_error_code_t timer_base_stop(st_timer_handle_t *timer_handle);
bool           timer_base_get_flag_update(st_timer_handle_t *timer_handle);
void           timer_base_clear_flag_update(st_timer_handle_t *timer_handle);

/* Timer output compare functions */
e_error_code_t timer_oc_start(st_timer_handle_t *timer_handle, uint32_t channel);
e_error_code_t timer_oc_stop(st_timer_handle_t *timer_handle, uint32_t channel);

/* Timer PWM functions */
e_error_code_t timer_pwm_start(st_timer_handle_t *timer_handle, uint32_t channel);
e_error_code_t timer_pwm_stop(st_timer_handle_t *timer_handle, uint32_t channel);

// TODO: input caputer, one pulse, encoder functions
