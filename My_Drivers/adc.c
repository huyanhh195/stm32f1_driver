#include "adc.h"
#include "register_helpers.h"
#include "register_defs.h"

static inline bool is_adc_valid(st_adc_handle_t *handle)
{
    /* Check vaild input-parameter */
    if (NULL == handle || NULL == handle->p_adc)
    {
        return false;
    }

    return true;
}

e_error_code_t adc_init(st_adc_handle_t *handle)
{
    e_error_code_t   ret_val  = EC_ERROR;
    st_adc_def_t    *p_adc    = NULL;
    st_adc_config_t *p_config = NULL;

    /* Check valid input-paramters */
    if (!is_adc_valid(handle))
    {
        return ret_val;
    }

    p_adc    = handle->p_adc;
    p_config = &handle->p_adc_config;

    /* Stop ADC peripheral on both regular and inject group */
    ret_val = adc_stop_conversion(handle);
    if (EC_OK != ret_val)
    {
        return ret_val;
    }

    /* Support 1 channel only */
    clear_register(&p_adc->CR1);

    /* Configure the CR2 register */
    set_bit(&p_adc->CR2, p_config->data_alignment); // right alignment
    // set_bit(&p_adc->CR2, p_config->continuous_mode); // Continuous conversion mode
    set_bit(&p_adc->CR2, ADC_CR2_EXTSEL_SWSTART); // SWSTART
    set_bit(&p_adc->CR2, ADC_CR2_EXTTRIG_ENABLE); // Software trigger

    /* Initialize 1 channel adc succesfully */
    ret_val = EC_OK;

    return ret_val;
}

e_error_code_t adc_deinit(st_adc_handle_t *handle)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_adc_valid(handle))
    {
        return ret_val;
    }

    /* TODO: Disbale clock for adc peripheral */

    ret_val = EC_OK;

    return ret_val;
}

e_error_code_t adc_start(st_adc_handle_t *handle)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_adc_valid(handle))
    {
        return ret_val;
    }

    /* Enable A/D converter */
    set_bit(&handle->p_adc->CR2, ADC_CR2_ADON_ON);

    /* Clear regular group conversion flag */
    clear_bit(&handle->p_adc->SR, ADC_SR_EOC_MASK);

    /* Start ADC convention on regular group with SW start */
    set_bit(&handle->p_adc->CR2, ADC_CR2_SWSTART_MASK | ADC_CR2_EXTSEL_SWSTART);

    ret_val = EC_OK;

    return ret_val;
}

e_error_code_t adc_stop(st_adc_handle_t *handle)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_adc_valid(handle))
    {
        return ret_val;
    }

    /* Disable A/D converter */
    clear_bit(&handle->p_adc->CR2, ADC_CR2_ADON_ON);

    return ret_val;
}

e_error_code_t adc_wait_conversion(st_adc_handle_t *handle, uint32_t timeout)
{
    uint32_t start_time = 0;

    /* Check valid input-paramters */
    if (!is_adc_valid(handle))
    {
        return EC_ERROR;
    }

    /* Capture time when entire function */
    start_time  = HAL_GetTick();
    timeout    += start_time;

    /* Wait EOC set by hardware */
    while (!check_bit(&handle->p_adc->SR, ADC_SR_EOC))
    {
        /* Check timeout */
        if (HAL_GetTick() > timeout)
        {
            return EC_TIMEOUT;
        }
    }

    /* Clear regular group conversion flag */
    clear_bit(&handle->p_adc->SR, ADC_SR_EOC | ADC_SR_STRT);

    return EC_OK;
}

e_error_code_t adc_stop_conversion(st_adc_handle_t *handle)
{
    e_error_code_t ret_val = EC_ERROR;

    /* Check valid input-paramters */
    if (!is_adc_valid(handle))
    {
        return ret_val;
    }

    /* Reset ADON bit */
    clear_bit(&handle->p_adc->CR2, ADC_CR2_ADON_ON);

    /* Clear SR register */
    clear_register(&handle->p_adc->SR);

    /* Verify ADON bit is reset already */
    if (!check_bit(&handle->p_adc->CR2, ADC_CR2_ADON_ON))
    {
        ret_val = EC_OK;
    }

    return ret_val;
}

e_error_code_t adc_calib()
{
    // /* Reset calibration */
    // set_bit(&p_adc->CR2, ADC_CR2_RSTCAL_MASK);
    // while (check_bit(&p_adc->CR2, ADC_CR2_RSTCAL_MASK))
    // {
    //     /* Wait for HW clear this bit */
    // }

    // /* Start calibration */
    // set_bit(&p_adc->CR2, ADC_CR2_CAL_MASK);
    // while (check_bit(&p_adc->CR2, ADC_CR2_CAL_MASK))
    // {
    //     /* Wait for HW clear this bit */
    // }
	
	return EC_OK;
}

uint32_t adc_get_value(st_adc_handle_t *handle)
{
    /* Check valid input-paramters */
    if (!is_adc_valid(handle))
    {
        return EC_ERROR;
    }

    return handle->p_adc->DR;
}

e_error_code_t adc_read_data(st_adc_handle_t *handle, uint16_t *data, uint32_t timeout)
{
    e_error_code_t ret_val;

    /* Check valid input-paramters */
    if (!is_adc_valid(handle) || NULL == data)
    {
        return EC_ERROR;
    }

    ret_val = adc_start(handle);
    if (EC_OK != ret_val)
    {
        return ret_val;
    }

    ret_val = adc_wait_conversion(handle, timeout);
    if (EC_OK == ret_val)
    {
        *data = (uint16_t)adc_get_value(handle);
    }

    adc_stop(handle);

    return EC_OK;
}

e_error_code_t adc_config_channel(st_adc_handle_t *handle, st_adc_channel_config_t *config)
{
    /* Check valid input-paramters */
    volatile uint32_t *reg_temp = NULL;

    if (!is_adc_valid(handle) || NULL == config)
    {
        return EC_ERROR;
    }

    /* Regular sequence configuration */
    if (config->rank < 7U) // rank 1 to 6
    {
        reg_temp = &handle->p_adc->SQR3;
    }
    else if (config->rank < 13U) // rank 7 to 12
    {
        reg_temp = &handle->p_adc->SQR2;
    }
    else //rank 13 to 16
    {
        reg_temp = &handle->p_adc->SQR1;
    }
    modify_register(reg_temp, ADC_SQR_MASK << 5 * (config->rank - 1), ADC_SQR_MASK << 5 * (config->rank - 1));

    /* Channel sampling time configuration */
    if (config->channel >= 10) // channel 10 to 15
    {
        reg_temp = &handle->p_adc->SMPR1;
    }
    else // channel 0 to 9
    {
        reg_temp = &handle->p_adc->SMPR2;
    }
    modify_register(reg_temp, ADC_SMPR_MASK << 3 * config->channel, config->sampling_time << 3 * config->channel);

    return EC_OK;
}
