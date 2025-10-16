/**
 * @file main.c
 * @brief Entry point for the Simple SOS Signal Generator
 *
 * This project targets the STM NUCLEO-F401RE board and uses the on-board LED1
 * on PA5 to output the SOS distress signal in Morse code automatically on
 * power-on.
 *
 * The application will initialize hardware, wait approximately 900 ms to
 * meet the requirement of starting within 1 ± 0.2 s after power-on, then
 * enter an infinite loop sending the SOS sequence every 10 seconds (start-to-start).
 */

#include "stm32f4xx_hal.h"
#include "sos.h"

/* Prototypes */
void SystemClock_Config(void);

int main(void)
{
    /* HAL library initialization (configures SysTick) */
    HAL_Init();

    /* Configure the system clock */
    SystemClock_Config();

    /* Initialize SOS module (configures PA5) */
    SOS_Init();

    /* Quick hardware test: turn LED on for 2 seconds to verify the LED/pin
     * wiring and board behavior. Remove or comment out this block after
     * verification. */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
    HAL_Delay(2000u);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

    /* Ensure first SOS starts within 1 ± 0.2 s after power-on.
     * Choose 900 ms (0.9 s) to be comfortably within 0.8-1.2 s window.
     */
    HAL_Delay(900u);

    /* Configure unit such that full SOS sequence ≈ 5 s (27 units total).
     * unit_ms = 5000 / 27 ≈ 185.185 -> use 185 ms
     */
    SOS_SetUnitMs(185u);

    /* Main loop: continuously send SOS sequences
     * Each SOS_SendOnce() ensures a start-to-start period of 10 seconds.
     */
    for (;;)
    {
        SOS_SendOnce();
    }
}

/**
 * @brief System Clock Configuration
 *
 * Minimal clock config that keeps the default reset configuration. For more
 * advanced clock setups use STM32CubeMX generated code and adjust here.
 */
void SystemClock_Config(void)
{
    /* Keep HSI as clock source and enable Prefetch/Flash settings are left
     * to the default reset configuration. This simple app does not require
     * a complex clock tree; adjust as required for portability.
     */
    RCC_OscInitTypeDef RCC_OscInitStruct = {0U};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0U};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    (void)HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    (void)HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}

/*
 * Provide SysTick handler to guarantee HAL tick is incremented. Some
 * toolchains/startup files may not provide a default handler that calls
 * HAL_IncTick/HAL_SYSTICK_IRQHandler, which causes HAL_Delay to stall.
 */
void SysTick_Handler(void)
{
    HAL_IncTick();
    HAL_SYSTICK_IRQHandler();
}
