#include "register_helpers.h"

uint32_t read_register(volatile const uint32_t *reg)
{
    if (NULL == reg)
    {
        return 0;
    }

    return *reg;
}

void write_register(volatile uint32_t *reg, uint32_t mask)
{
    if (NULL == reg)
    {
        return;
    }

    *reg = mask;
}

void clear_register(volatile uint32_t *reg)
{
    if (NULL == reg)
    {
        return;
    }

    *reg = 0x0U;
}

void modify_register(volatile uint32_t *reg, uint32_t clear_mask, uint32_t set_mask)
{
    if (NULL == reg)
    {
        return;
    }

    uint32_t reg_value = read_register(reg);

    /* Clear the specified bits*/
    reg_value &= ~clear_mask;

    /* Set the specified bits */
    reg_value |= set_mask;

    write_register(reg, reg_value);
}

void set_bit(volatile uint32_t *reg, uint32_t mask)
{
    if (NULL == reg)
    {
        return;
    }

    volatile uint32_t reg_value  = read_register(reg);
    reg_value                   |= mask;

    write_register(reg, reg_value);
}

void clear_bit(volatile uint32_t *reg, uint32_t mask)
{
    if (NULL == reg)
    {
        return;
    }

    volatile uint32_t reg_value  = read_register(reg);
    reg_value                   &= ~mask;

    write_register(reg, reg_value);
}

void toggle_bit(volatile uint32_t *reg, uint32_t mask)
{
    if (NULL == reg)
    {
        return;
    }

    volatile uint32_t reg_value  = read_register(reg);
    reg_value                   ^= mask;

    write_register(reg, reg_value);
}

bool check_bit(volatile const uint32_t *reg, uint32_t mask)
{
    if (NULL == reg)
    {
        return false;
    }

    volatile uint32_t reg_value = read_register(reg);

    return ((reg_value & mask) != 0);
}
