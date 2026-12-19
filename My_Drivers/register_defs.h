#ifndef REGISTER_DEFS_H
#define REGISTER_DEFS_H

#include <stdint.h>

/** 
  * @brief General Purpose I/O
  */
typedef struct
{
    volatile uint32_t CRL;  // Port configuration register low (0 .. 7)
    volatile uint32_t CRH;  // Port configuration register high (8 .. 15)
    volatile uint32_t IDR;  // Port input data register
    volatile uint32_t ODR;  // Port output data register
    volatile uint32_t BSRR; // Port bit set/reset register
    volatile uint32_t BRR;  // Port bit reset register
    volatile uint32_t LCKK; // Port configuration lock register
} st_gpio_def_t;

/** 
  * @brief RCC 
  */
typedef struct
{
    volatile uint32_t CR;       // Clock control register
    volatile uint32_t CFGR;     // Clock configuration register
    volatile uint32_t CIR;      // Clock interrupt register
    volatile uint32_t APB2RSTR; // APB2 peripheral reset register
    volatile uint32_t APB1RSTR; // APB1 peripheral reset register
    volatile uint32_t AHBENR;   // AHB peripheral clock enable register
    volatile uint32_t APB2ENR;  // APB2 peripheral clock enable register
    volatile uint32_t APB1ENR;  // APB1 peripheral clock enable register
    volatile uint32_t BDCR;     // Backup domain control register
    volatile uint32_t CSR;      // Control/status register
} st_rcc_def_t;

/**
  * @brief TIM Timers
  */
typedef struct
{
    volatile uint32_t CR1;   // TIM control register 1
    volatile uint32_t CR2;   // TIM control register 2
    volatile uint32_t SMCR;  // TIM slave mode control register
    volatile uint32_t DIER;  // TIM DMA/Interrupt enable register
    volatile uint32_t SR;    // TIM status register
    volatile uint32_t EGR;   // TIM event generation register
    volatile uint32_t CCMR1; // TIM capture/compare mode register 1
    volatile uint32_t CCMR2; // TIM capture/compare mode register 2
    volatile uint32_t CCER;  // TIM capture/compare enable register
    volatile uint32_t CNT;   // TIM counter
    volatile uint32_t PSC;   // TIM prescaler
    volatile uint32_t ARR;   // TIM auto-reload register
    volatile uint32_t CCR1;  // TIM capture/compare register 1
    volatile uint32_t CCR2;  // TIM capture/compare register 1
    volatile uint32_t CCR3;  // TIM capture/compare register 1
    volatile uint32_t CCR4;  // TIM capture/compare register 1
    volatile uint32_t DCR;   // TIM DMA control register
    volatile uint32_t DMAR;  // TIM DMA address for full transfer
} st_timer_def_t;

/**
  * @brief ADC registers
  */
typedef struct
{
    volatile uint32_t SR;    // ADC Status register
    volatile uint32_t CR1;   // ADC Control register 1
    volatile uint32_t CR2;   // ADC Control register 2
    volatile uint32_t SMPR1; // ADC Sample time register 1 (Channels 10 to 17)
    volatile uint32_t SMPR2; // ADC Sample time register 2 (Channels 0 to 9)
    volatile uint32_t JOFR1; // ADC Injected channel data offset register 1
    volatile uint32_t JOFR2; // ADC Injected channel data offset register 2
    volatile uint32_t JOFR3; // ADC Injected channel data offset register 3
    volatile uint32_t JOFR4; // ADC Injected channel data offset register 4
    volatile uint32_t HTR;   // ADC Analog watchdog high threshold register
    volatile uint32_t LTR;   // ADC Analog watchdog low threshold register
    volatile uint32_t SQR1;  // ADC Regular sequence register 1 (Ranks 13 to 16)
    volatile uint32_t SQR2;  // ADC Regular sequence register 2 (Ranks 7 to 12)
    volatile uint32_t SQR3;  // ADC Regular sequence register 3 (Ranks 1 to 6)
    volatile uint32_t JSQR;  // ADC Injected sequence register
    volatile uint32_t JDR1;  // ADC Injected data register 1
    volatile uint32_t JDR2;  // ADC Injected data register 2
    volatile uint32_t JDR3;  // ADC Injected data register 3
    volatile uint32_t JDR4;  // ADC Injected data register 4
    volatile uint32_t DR;    // ADC Regular data register
} st_adc_def_t;

/** 
  * @brief Peripheral memrory map
  */
#define PERIPHERAL_BASE (0x40000000UL) // Peripheral base address in the alias region

#define APB1_PERIPH_BASE PERIPHERAL_BASE
#define APB2_PERIPH_BASE (PERIPHERAL_BASE + 0x00010000UL)
#define AHB_PERIPH_BASE  (PERIPHERAL_BASE + 0x00020000UL)

#define GPIO_BASE_A (APB2_PERIPH_BASE + 0x00000800UL) // GPIO port A base address
#define GPIO_BASE_B (APB2_PERIPH_BASE + 0x00000C00UL) // GPIO port B base address
#define GPIO_BASE_C (APB2_PERIPH_BASE + 0x00001000UL) // GPIO port C base address
#define GPIO_BASE_D (APB2_PERIPH_BASE + 0x00001400UL) // GPIO port D base address
#define GPIO_BASE_E (APB2_PERIPH_BASE + 0x00001800UL) // GPIO port E base address

#define ADC_1_BASE (APB2_PERIPH_BASE + 0x00002400UL) // ADC 1 base address
#define ADC_2_BASE (APB2_PERIPH_BASE + 0x00002800UL) // ADC 2 base address

#define RCC_PERIPH_BASE (AHB_PERIPH_BASE + 0x00001000UL) // Reset and clock control base address

#define TIMER1_BASE (APB2_PERIPH_BASE + 0x000002C00UL)
#define TIMER2_BASE (APB1_PERIPH_BASE + 0x000000000UL)
#define TIMER3_BASE (APB1_PERIPH_BASE + 0x00000400UL)
#define TIMER4_BASE (APB1_PERIPH_BASE + 0x00000800UL)

/** 
  * @brief Peripheral declarations
  */
#define GPIO_PORT_A ((st_gpio_def_t *)GPIO_BASE_A) // GPIO port A
#define GPIO_PORT_B ((st_gpio_def_t *)GPIO_BASE_B) // GPIO port B
#define GPIO_PORT_C ((st_gpio_def_t *)GPIO_BASE_C) // GPIO port C
#define GPIO_PORT_D ((st_gpio_def_t *)GPIO_BASE_D) // GPIO port D
#define GPIO_PORT_E ((st_gpio_def_t *)GPIO_BASE_E) // GPIO port E

#define RCC_PERIPH ((st_rcc_def_t *)RCC_PERIPH_BASE) // RCC peripheral

#define ADC1_PERIPH ((st_adc_def_t *)ADC_1_BASE)
#define ADC2_PERIPH ((st_adc_def_t *)ADC_2_BASE)

#define TIMER1 ((st_timer_def_t *)TIMER1_BASE) // Timer 1 peripheral
#define TIMER2 ((st_timer_def_t *)TIMER2_BASE) // Timer 2 peripheral
#define TIMER3 ((st_timer_def_t *)TIMER3_BASE) // Timer 3 peripheral
#define TIMER4 ((st_timer_def_t *)TIMER4_BASE) // Timer 4 peripheral

#endif /* REGISTER_DEFS_H */
