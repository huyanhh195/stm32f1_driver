#include "timer.h"
#include "register_helpers.h"

static inline bool is_timer_valid(st_timer_handle_t *timer_handle)
{
    if (NULL == timer_handle || NULL == timer_handle->p_timer)
    {
        return false;
    }

    return true;
}

static inline void timer_enable(st_timer_handle_t *handle)
{
    set_bit(&handle->p_timer->CR1, TIMER_CR1_CEN_MASK); // Set CEN bit
}

static inline void timer_disable(st_timer_handle_t *handle)
{
    clear_bit(&handle->p_timer->CR1, TIMER_CR1_CEN_MASK); // Clear CEN bit
}

static inline void timer_ccx_cmd(st_timer_handle_t *handle, uint32_t channel, uint32_t cmd)
{
    const uint32_t clear_mask = TIMER_OC_MODE_MASK << (channel & 0x1FU);
    const uint32_t set_mask   = cmd << (channel & 0x1FU);

    /* Check valid input-paramters */
    if (!is_timer_valid(handle))
    {
        return;
    }

    /* Enable/disable capture*/
    modify_register(&handle->p_timer->CCER, clear_mask, set_mask);
}

e_error_code_t timer_base_init(st_timer_handle_t *handle)
{
    e_error_code_t         ret_val = EC_ERROR;
    st_timer_def_t        *timer   = NULL;
    st_timer_base_config_t timer_config;

    /* Check valid input-paramters */
    if (!is_timer_valid(handle))
    {
        return ret_val;
    }

    /* Check if timer already reset */
    if (handle->status != TIMER_STATUS_RESET)
    {
        return ret_val;
    }

    /* Configure timer base */
    handle->status = TIMER_STATUS_BUSY; // busy state when configuring timer

    timer        = handle->p_timer;
    timer_config = handle->timer_base_config;

    /* Configure timer base unit */
    clear_register(&timer->CR1);                              // Clear all bits of CR1 register
    write_register(&timer->CR1, timer_config.counter_mode);   // Select counter mode
    write_register(&timer->CR1, timer_config.direction);      // Select the direction
    write_register(&timer->CR1, timer_config.clock_devision); // Select the clock devision

    /* Set the prescaler and auto reload immediately */
    write_register(&timer->ARR, timer_config.period);    // Set the auto reload value
    write_register(&timer->PSC, timer_config.prescaler); // Set the prescaler
    write_register(&timer->EGR, TIMER_EGR_UG_MASK);      // Update prescaler and period immediately

    /* Clear the UIF flag if it is set */
    if (check_bit(&timer->SR, TIMER_SR_UIF_MASK))
    {
        clear_bit(&timer->SR, TIMER_SR_UIF_MASK);
    }

    handle->status = TIMER_STATUS_READY; // ready state when timer is configured

    return ret_val;
}

e_error_code_t timer_base_deinit(st_timer_handle_t *timer_handle)
{
    e_error_code_t ret_val = EC_ERROR;

    if (NULL == timer_handle)
    {
        return ret_val;
    }

    timer_handle->status = TIMER_STATUS_BUSY;

    /* TODO: Disbale clock of timer */

    timer_handle->status = TIMER_STATUS_RESET;

    return ret_val;
}

e_error_code_t timer_base_start(st_timer_handle_t *timer_handle)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_timer_valid(timer_handle))
    {
        return ret_val;
    }

    /* Ensure timer is alread */
    if (TIMER_STATUS_READY != timer_handle->status)
    {
        return ret_val;
    }

    /* Set status to busy */
    timer_handle->status = TIMER_STATUS_BUSY;

    /* Enable timer */
    set_bit(&timer_handle->p_timer->CR1, TIMER_CR1_CEN_MASK); // Set CEN bit

    ret_val = EC_OK;

    return ret_val;
}

e_error_code_t timer_base_stop(st_timer_handle_t *timer_handle)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_timer_valid(timer_handle))
    {
        return ret_val;
    }

    /* Disable timer */
    clear_bit(&timer_handle->p_timer->CR1, TIMER_CR1_CEN_MASK); // Clear CEN bit

    /* Set status to ready */
    timer_handle->status = TIMER_STATUS_READY;

    ret_val = EC_OK;

    return ret_val;
}

bool timer_base_get_flag_update(st_timer_handle_t *timer_handle)
{
    bool ret_val = false;

    /* Check valid input-paramters */
    if (!is_timer_valid(timer_handle))
    {
        return ret_val;
    }

    /* Bit will be asserted by HW */
    ret_val = check_bit(&timer_handle->p_timer->SR, TIMER_SR_UIF_MASK);

    return ret_val;
}

void timer_base_clear_flag_update(st_timer_handle_t *timer_handle)
{
    /* Check valid input-paramters */
    if (!is_timer_valid(timer_handle))
    {
        return;
    }

    /* Clear the UIF flag */
    clear_bit(&timer_handle->p_timer->SR, TIMER_SR_UIF_MASK);
}

e_error_code_t timer_oc_start(st_timer_handle_t *timer_handle, uint32_t channel)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_timer_valid(timer_handle))
    {
        return ret_val;
    }

    /* Ensure timer is alread */
    if (TIMER_STATUS_READY != timer_handle->status)
    {
        return ret_val;
    }

    /* Set status to busy */
    timer_handle->status = TIMER_STATUS_BUSY;

    /* Configure the output compare mode */
    set_bit(&timer_handle->p_timer->CCER, TIMER_OC_MODE_MASK << channel);

    /* Enable timer */
    set_bit(&timer_handle->p_timer->CR1, TIMER_CR1_CEN_MASK); // Set CEN bit

    ret_val = EC_OK;

    return ret_val;
}

e_error_code_t timer_oc_stop(st_timer_handle_t *timer_handle, uint32_t channel)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_timer_valid(timer_handle))
    {
        return ret_val;
    }

    /* Disable the output compare mode */
    clear_bit(&timer_handle->p_timer->CCER, 0x3U << channel); // Clear bit CCxP, CCxE

    /* Disable timer */
    clear_bit(&timer_handle->p_timer->CR1, TIMER_CR1_CEN_MASK); // Clear CEN bit

    /* Set status to ready */
    timer_handle->status = TIMER_STATUS_READY;

    ret_val = EC_OK;

    return ret_val;
}

e_error_code_t timer_pwm_start(st_timer_handle_t *timer_handle, uint32_t channel)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_timer_valid(timer_handle))
    {
        return ret_val;
    }

    /* Ensure timer is alread */
    if (TIMER_STATUS_READY != timer_handle->status)
    {
        return ret_val;
    }

    /* Set status to busy */
    timer_handle->status = TIMER_STATUS_BUSY;

    /* Configure the output compare mode */
    timer_ccx_cmd(timer_handle, channel, 1);

    /* Enable timer */
    timer_enable(timer_handle);

    ret_val = EC_OK;

    return ret_val;
}

e_error_code_t timer_pwm_stop(st_timer_handle_t *timer_handle, uint32_t channel)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_timer_valid(timer_handle))
    {
        return ret_val;
    }

    /* Verify timer already running */
    if (TIMER_STATUS_BUSY != timer_handle->status)
    {
        return ret_val;
    }

    /* Disable the output compare mode */
    clear_bit(&timer_handle->p_timer->CCER, 0x3U << channel); // Clear bit CCxP, CCxE

    /* Disable timer */
    timer_disable(timer_handle);

    /* Set status to ready */
    timer_handle->status = TIMER_STATUS_READY;

    ret_val = EC_OK;

    return ret_val;
}
