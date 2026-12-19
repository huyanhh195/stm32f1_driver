/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "rcc.h"
#include "gpio.h"
#include "adc.h"
#include "timer.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
// #define DEBUG_GPIO
// #define DEBUG_ADC
#define DEBUG_TIMER_BASE_POLLING

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
// Variable for debug GPIO
e_gpio_state_t state;

// Variable for debug ADC
st_adc_handle_t g_adc_handle;
uint16_t        value   = 0;
float           voltage = 0;

// Variable for debug TIMER
st_timer_handle_t g_timer_handle;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void        SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
void init_my_gpio(void);
void init_adc_pa0(void);
void init_basic_timer(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    /* USER CODE BEGIN 2 */
#ifdef DEBUG_GPIO
    init_my_gpio();
#elif defined(DEBUG_ADC)
    init_adc_pa0();
#elif defined(DEBUG_TIMER_BASE_POLLING)
    init_basic_timer();
    init_my_gpio();

    timer_base_start(&g_timer_handle);

#endif
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
#ifdef DEBUG_GPIO // debug gpio peripheral
        gpio_write(GPIO_PORT_C, GPIO_13, GPIO_STATE_HIGH);
        HAL_Delay(100);
        state = gpio_read(GPIO_PORT_C, GPIO_13);
        gpio_write(GPIO_PORT_C, GPIO_13, GPIO_STATE_LOW);
        state = gpio_read(GPIO_PORT_C, GPIO_13);
        HAL_Delay(100);

#elif defined(DEBUG_ADC)                // debug adc peripheral
        if (EC_OK == adc_read_data(&g_adc_handle, &value, 500))
        {
            voltage = (value * 3.3f) / 4095.0f;
        }

        HAL_Delay(100);
#elif defined(DEBUG_TIMER_BASE_POLLING) // debug timer base polling
        if (timer_base_get_flag_update(&g_timer_handle))
        {
            gpio_toggle(GPIO_PORT_C, GPIO_13);
            timer_base_clear_flag_update(&g_timer_handle);
        }

#endif
    }
    /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
    RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_NONE;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
  */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
    /* USER CODE BEGIN MX_GPIO_Init_1 */

    /* USER CODE END MX_GPIO_Init_1 */

    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* USER CODE BEGIN MX_GPIO_Init_2 */

    /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void init_my_gpio()
{
    rcc_gpio_clock_enable(GPIO_PORT_C);

    const st_gpio_config_t gpio_pin_13 = {.pin = GPIO_13, .mode = MY_GPIO_MODE_OUT_PP, .speed = MY_GPIO_SPEED_LOW};
    gpio_init(GPIO_PORT_C, &gpio_pin_13);
}

void init_adc_pa0()
{
    rcc_adc_clock_enable(GPIO_PORT_A, ADC_IF_1);

    const st_gpio_config_t gpio_pin_0 = {.pin = GPIO_0, .mode = MY_GPIO_MODE_ANALOG, .speed = MY_GPIO_SPEED_LOW};
    gpio_init(GPIO_PORT_A, &gpio_pin_0);

    st_adc_config_t adc_config = {.data_alignment = ADC_CR2_ALIGN_MASK};

    g_adc_handle.p_adc        = ADC1_PERIPH;
    g_adc_handle.p_adc_config = adc_config;

    adc_init(&g_adc_handle);
}

void init_basic_timer()
{
    rcc_timer_clock_enable(TIMER_IF_2);

    g_timer_handle.p_timer                     = TIMER2;
    g_timer_handle.timer_base_config.prescaler = 7999;
    g_timer_handle.timer_base_config.period    = 9999;

    timer_base_init(&g_timer_handle);
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
