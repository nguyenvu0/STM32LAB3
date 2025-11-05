#include "main.h"
#include "stm32f1xx_hal.h"

#include "input_reading.h"
#include "input_processing.h"
#include "display.h"
#include "timer.h"
#include "global.h"

/* Global timer handle used by ISRs and stm32f1xx_it.c */
TIM_HandleTypeDef htim2;

/* Prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    MX_GPIO_Init();
    MX_TIM2_Init();

    /* Ensure outputs are in known (OFF) state before enabling timer */
    /* LEDs are active-high: OFF => RESET */
    HAL_GPIO_WritePin(GPIOA,
        PIN_RED_1_Pin | PIN_YELLOW_1_Pin | PIN_GREEN_1_Pin |
        PIN_RED_2_Pin | PIN_YELLOW_2_Pin | PIN_GREEN_2_Pin,
        GPIO_PIN_RESET);

    /* All 7-seg pins -> RESET (off) */
    HAL_GPIO_WritePin(GPIOA,
        PIN_INP_SEG0_0_Pin | PIN_INP_SEG0_1_Pin | PIN_INP_SEG0_2_Pin | PIN_INP_SEG0_3_Pin,
        GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,
        PIN_INP_SEG1_0_Pin|PIN_INP_SEG1_1_Pin|PIN_INP_SEG1_2_Pin|PIN_INP_SEG1_3_Pin|
        PIN_INP_SEG2_0_Pin|PIN_INP_SEG2_1_Pin|PIN_INP_SEG2_2_Pin|PIN_INP_SEG2_3_Pin|
        PIN_INP_SEG3_0_Pin|PIN_INP_SEG3_1_Pin|PIN_INP_SEG3_2_Pin|PIN_INP_SEG3_3_Pin|
        PIN_INP_SEG_MODE_0_Pin|PIN_INP_SEG_MODE_1_Pin|PIN_INP_SEG_MODE_2_Pin|PIN_INP_SEG_MODE_3_Pin,
        GPIO_PIN_RESET);

    HAL_Delay(10);

    /* Start 10ms tick */
    HAL_TIM_Base_Start_IT(&htim2);

    /* Init display and FSM */
    display_init();
    mode = MODE_1;
    status = INIT;

    /* Start software timers */
    setTimer1(1000); // 1s tick for main countdown
    setTimer2(250);  // 250ms blink for modify modes

    while (1)
    {
        fsm_for_input_processing();
    }
}

/* System Clock Config - HSI default */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) { Error_Handler(); }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK) { Error_Handler(); }
}

/* TIM2 init (10ms tick). Assumes 8 MHz HSI. */
static void MX_TIM2_Init(void)
{
    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};

    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 7999;      // 8 MHz / 8000 = 1 kHz
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 9;            // 10 ticks -> 10 ms
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    if (HAL_TIM_Base_Init(&htim2) != HAL_OK) { Error_Handler(); }

    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK) { Error_Handler(); }

    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK) { Error_Handler(); }

    /* Enable TIM2 IRQ */
    HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
}

/* GPIO init */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* Traffic LEDs on PA3..PA8 */
    GPIO_InitStruct.Pin = PIN_RED_1_Pin|PIN_YELLOW_1_Pin|PIN_GREEN_1_Pin|
                          PIN_RED_2_Pin|PIN_YELLOW_2_Pin|PIN_GREEN_2_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 7seg group 0 (PA12..PA15) */
    GPIO_InitStruct.Pin = PIN_INP_SEG0_0_Pin|PIN_INP_SEG0_1_Pin|PIN_INP_SEG0_2_Pin|PIN_INP_SEG0_3_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 7seg group 1..3 and MODE pins on PB */
    GPIO_InitStruct.Pin = PIN_INP_SEG1_0_Pin|PIN_INP_SEG1_1_Pin|PIN_INP_SEG1_2_Pin|PIN_INP_SEG1_3_Pin|
                          PIN_INP_SEG2_0_Pin|PIN_INP_SEG2_1_Pin|PIN_INP_SEG2_2_Pin|PIN_INP_SEG2_3_Pin|
                          PIN_INP_SEG3_0_Pin|PIN_INP_SEG3_1_Pin|PIN_INP_SEG3_2_Pin|PIN_INP_SEG3_3_Pin|
                          PIN_INP_SEG_MODE_0_Pin|PIN_INP_SEG_MODE_1_Pin|PIN_INP_SEG_MODE_2_Pin|PIN_INP_SEG_MODE_3_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* Buttons PA9..PA11 - inputs with pull-down (button connects to VCC when pressed) */
    GPIO_InitStruct.Pin = BUTTON_PIN_0_Pin|BUTTON_PIN_1_Pin|BUTTON_PIN_2_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/* TIM callback every 10 ms */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2)
    {
        button_reading();    // debounced sampling (fires every 10ms)
        timer_run_fromISR(); // decrement software timers
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {}
}
