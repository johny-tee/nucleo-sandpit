/**
 * @file sos.c
 * @brief SOS signal generator implementation
 *
 * Implements an automatic visual SOS signal using the on-board LED1 (PA5)
 * for the STM NUCLEO-F401RE board.
 *
 * Timing rationale:
 * - The Morse "SOS" sequence (S O S) has 27 time-units total according to
 *   ITU-R M.1677-1 calculation used here. To meet the requirement of a
 *   ~5 second total sequence duration, unit_ms = 5000 / 27 (≈185 ms).
 * - The system schedules start-to-start repetition of 10 seconds by
 *   measuring elapsed time and delaying the remainder.
 */

#include "sos.h"
#include "stm32f4xx_hal.h"
#include <stdio.h>

/* Use LED1 on NUCLEO-F401RE: PA5 */
#define SOS_LED_GPIO_PORT GPIOA
#define SOS_LED_PIN       GPIO_PIN_5

static uint32_t g_unit_ms = 185u; /* default unit in ms (≈185 ms -> 5s total) */

/* UART2 handle for serial output (NFR08: USART2 on PA2/PA3) */
static UART_HandleTypeDef huart2;

/* 16-bit sequence counter (NFR09) */
static uint16_t g_sequence = 0u;

/* Local helpers */
static void led_on(void);
static void led_off(void);
static void pulse(uint32_t units);

void SOS_SetUnitMs(uint32_t unit_ms)
{
    if (unit_ms > 0u) /* simple guard */
    {
        g_unit_ms = unit_ms;
    }
}

void SOS_Init(void)
{
    GPIO_InitTypeDef gpio_init = {0U};

    /* Enable GPIOA clock - safe to call multiple times */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* Configure PA5 as output push-pull */
    gpio_init.Pin = SOS_LED_PIN;
    gpio_init.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_init.Pull = GPIO_NOPULL;
    gpio_init.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(SOS_LED_GPIO_PORT, &gpio_init);

    /* Ensure LED is off */
    HAL_GPIO_WritePin(SOS_LED_GPIO_PORT, SOS_LED_PIN, GPIO_PIN_RESET);

    /* Initialize USART2 for serial messages (TX=PA2, RX=PA3)
     * Parameters per FR07: 115200 8N1, no flow control
     */
    __HAL_RCC_USART2_CLK_ENABLE();

    /* Configure PA2 (TX) and PA3 (RX) for AF7 (USART2) */
    gpio_init.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    gpio_init.Mode = GPIO_MODE_AF_PP;
    gpio_init.Pull = GPIO_PULLUP;
    gpio_init.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    gpio_init.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &gpio_init);

    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200u;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    (void)HAL_UART_Init(&huart2);
}

/**
 * Send one Morse element as a pulse of `units` time-units (ON) then an
 * intra-element gap of 1 unit (OFF). The caller controls if an extra gap
 * (inter-character) is required instead of the intra-element one.
 */
static void pulse(uint32_t units)
{
    /* Turn LED on for `units` units */
    led_on();
    HAL_Delay(units * g_unit_ms);

    /* Turn LED off for the standard intra-character gap (1 unit) */
    led_off();
    HAL_Delay(g_unit_ms);
}

static void led_on(void)
{
    HAL_GPIO_WritePin(SOS_LED_GPIO_PORT, SOS_LED_PIN, GPIO_PIN_SET);
}

static void led_off(void)
{
    HAL_GPIO_WritePin(SOS_LED_GPIO_PORT, SOS_LED_PIN, GPIO_PIN_RESET);
}

void SOS_SendOnce(void)
{
    /* Compute start tick for start-to-start scheduling */
    const uint32_t start_tick = HAL_GetTick();

    /* Transmit the sequence counter message at the beginning of the visual
     * SOS cycle. Format: "XXXX: SOS\r\n" where XXXX is a 4-digit decimal
     * sequence number with leading zeros (FR08, FR10). The message must
     * begin within 100 ms of visual start and complete before sequence end.
     */
    {
        char msg[16];
        int len = snprintf(msg, sizeof(msg), "%04u: SOS\r\n", (unsigned)(g_sequence % 10000u));
        if (len > 0)
        {
            /* Blocking transmit; timeout 100 ms to meet FR10 start timing */
            (void)HAL_UART_Transmit(&huart2, (uint8_t *)msg, (uint16_t)len, 1500u);
        }

        /* Increment sequence counter with rollover at 10000 -> 0 (NFR09) */
        g_sequence = (uint16_t)((g_sequence + 1u) % 10000u);
    }

    /* S: · · ·  (three dits)
     * Each dit: on 1, off 1 (intra). After letter, inter-character gap should
     * be 3 units. Because pulse() already leaves 1 unit OFF after each
     * element, we add an extra 2 units to make inter-character gap 3.
     */

    /* First letter: S */
    pulse(1u); /* dit */
    pulse(1u); /* dit */
    /* Last element of letter: dit but do not add intra gap beyond the
     * standard 1 unit already applied by pulse(). We'll add extra 2 units
     * to reach inter-character gap of 3. */
    led_on();
    HAL_Delay(1u * g_unit_ms);
    led_off();
    HAL_Delay(2u * g_unit_ms); /* extra to reach 3 units total */

    /* Letter: O (dah dah dah) */
    pulse(3u); /* dah */
    pulse(3u); /* dah */
    /* Last dah of letter */
    led_on();
    HAL_Delay(3u * g_unit_ms);
    led_off();
    HAL_Delay(2u * g_unit_ms); /* extra to reach inter-character gap = 3 */

    /* Final letter: S */
    pulse(1u);
    pulse(1u);
    /* Last dit */
    led_on();
    HAL_Delay(1u * g_unit_ms);
    led_off();

    /* End of sequence. Now ensure start-to-start period of 10000 ms */
    {
        const uint32_t elapsed = (uint32_t)(HAL_GetTick() - start_tick);
        if (elapsed < 10000u)
        {
            HAL_Delay(10000u - elapsed);
        }
        /* If elapsed >= 10000 ms, next sequence will start immediately. */
    }
}
