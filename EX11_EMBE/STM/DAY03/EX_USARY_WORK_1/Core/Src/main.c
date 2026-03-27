/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : LED Blink & UART Control (Interrupt-based)
  ******************************************************************************
  */
/* USER CODE END Header */

#include "main.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

// LED 제어 및 상태 변수
uint32_t blink_interval_ms = 1000;
uint32_t last_tick = 0;
uint8_t led_state = 0;

uint8_t yellow_on = 1;
uint8_t green_on = 1;

// UART 수신용 변수
uint8_t rx_byte = 0;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
void process_uart_input(uint8_t byte);
void uart_print(const char* msg);
void UART2_Start_RX_IT(void);

/* USER CODE BEGIN 0 */
// UART RX 인터럽트 시작 함수
void UART2_Start_RX_IT(void)
{
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

// UART RX 수신 완료 콜백 함수
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART2)
    {
        process_uart_input(rx_byte);
        UART2_Start_RX_IT();
    }
}

void process_uart_input(uint8_t byte)
{
    static char num_buf[10];
    static uint8_t num_idx = 0;


    HAL_UART_Transmit(&huart2, &byte, 1, 100);


    if (byte == '\r' || byte == '\n')
    {
        if (num_idx > 0)
        {
            num_buf[num_idx] = '\0';
            uint32_t new_val = atoi(num_buf);


            if (new_val >= 20) {
                blink_interval_ms = new_val;
                char msg[64];
                sprintf(msg, "\r\n[Interval Changed] %lu ms\r\n> ", blink_interval_ms);
                uart_print(msg);
            } else {
                uart_print("\r\n[Error] Too small value! (Min: 20)\r\n> ");
            }

            // 버퍼 초기화
            num_idx = 0;
            memset(num_buf, 0, sizeof(num_buf));
        }
        else {
            uart_print("\r\n> ");
        }
    }

    else if (byte >= '0' && byte <= '9')
    {
        if (num_idx < sizeof(num_buf) - 1) {
            num_buf[num_idx++] = byte;
        }
    }

    else if (byte == 'y' || byte == 'Y') {
        yellow_on = 1; green_on = 0;
        uart_print("\r\n[Mode] Yellow ON, Green OFF\r\n> ");
    }
    else if (byte == 'g' || byte == 'G') {
        yellow_on = 0; green_on = 1;
        uart_print("\r\n[Mode] Yellow OFF, Green ON\r\n> ");
    }
    else if (byte == 'b' || byte == 'B') {
        yellow_on = 1; green_on = 1;
        uart_print("\r\n[Mode] Both LEDs Enabled\r\n> ");
    }
    else if (byte == 'o' || byte == 'O') {
        yellow_on = 0; green_on = 0;
        uart_print("\r\n[Mode] All LEDs OFF\r\n> ");
    }
}

void uart_print(const char* msg)
{
    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
}
/* USER CODE END 0 */

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART2_UART_Init();

    // NVIC(인터럽트 컨트롤러) 활성화 - 타자가 안 먹히는 것을 방지
    HAL_NVIC_SetPriority(USART2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);

    HAL_Delay(100); // 시스템 안정화
    uart_print("--- STM32 UART Control Ready ---\r\n");
    uart_print("Commands: Y, G, B, O | Speed: 1~9\r\n> ");

    UART2_Start_RX_IT(); // 인터럽트 모드 수신 시작

    while (1)
    {
        uint32_t now = HAL_GetTick();

        // Non-blocking 방식의 LED 깜빡임 로직
        if(now - last_tick >= blink_interval_ms)
        {
            last_tick = now;
            led_state = !led_state;

            if(yellow_on)
                HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, led_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
            else
                HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);

            if(green_on)
                HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, led_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
            else
                HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
        }
    }
}

/* ------------------------- 주변장치 설정 함수 ----------------------------- */

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = 16;
    RCC_OscInitStruct.PLL.PLLN = 336;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
    RCC_OscInitStruct.PLL.PLLQ = 2;
    RCC_OscInitStruct.PLL.PLLR = 2;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
}

static void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart2);
}

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOA, LED1_Pin|LED2_Pin, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = LED1_Pin|LED2_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

// 실제 인터럽트가 발생했을 때 호출되는 핸들러 (이게 없으면 타자가 안 먹힘)

void Error_Handler(void)
{
    __disable_irq();
    while(1){}
}
