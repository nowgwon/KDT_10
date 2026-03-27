/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  *                   BY DMA
  *                   STM32를 PC와 UART 터미널로 연결하여
  *                   명령어(on/off/speed)를 실시간으로 입력·처리하는 CLI(콘솔) 시스템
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
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
//  64 : 아주 짧은 명령만 (on/off 정도)
// 128 : 일반적인 CLI에 무난 (권장)
// 256 : 여유 많음 (강력 권장, RAM 여유 있으면)
#define RX_DMA_BUF_SIZE  128     // DMA 수신 버퍼 크기
#define LINE_BUF_SIZE    128     // 한 줄 명령 버퍼 크기
#define TXQ_SIZE         256     // TX DMA 대기(1칸) 버퍼 크기
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart2_tx;

/* USER CODE BEGIN PV */
// UART(DMA+IDLE)로 들어오는 데이터를 한 줄 명령으로 만들기 위한 변수
/* ---------------------------
 * RX 관련 버퍼/상태
 * --------------------------- */
static uint8_t  rx_dma_buf[RX_DMA_BUF_SIZE]; // DMA가 채우는 수신 버퍼
static char     line_buf[LINE_BUF_SIZE];     // 엔터(\r/\n)까지 누적하는 라인 버퍼
static uint16_t line_len = 0;                // line_buf에 누적된 길이

// LED ON/OFF 여부 및 속도 설정
static int led_on    = 0;
static int speed_val = 0;

/* ---------------------------
 * TX DMA 안전 전송용(간단 1칸 큐)
 *  - tx_busy=1이면 DMA 전송 중
 *  - txq_len>0이면 “대기 메시지 1개” 존재
 * --------------------------- */
static volatile uint8_t  tx_busy = 0;
static char              txq_buf[TXQ_SIZE];
static volatile uint16_t txq_len = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* =========================================================
 * 함수이름 : uart_send
 * 함수기능 : 문자열을 UART로 전송(블로킹)
 * 매개변수 : s - 널 종료 문자열
 * 반환값   : 없음
 * ========================================================= */
static void uart_send(const char *s)
{
  HAL_UART_Transmit(&huart2, (uint8_t*)s, (uint16_t)strlen(s), 100);
}

/* =========================================================
 * 함수이름 : uart_send_dma_safe
 * 함수기능 : TX DMA로 문자열 전송(연속 호출 안전)
 * 매개변수 : s - 널 종료 문자열
 * 반환값   : 없음
 * 동작개요 :
 *  - 전송 중이 아니면 즉시 HAL_UART_Transmit_DMA() 시작
 *  - 전송 중이면 “대기 버퍼 1개”에 저장(이미 대기중이면 이번 건 버림)
 * 주의 :
 *  - “대기 1개”만 지원하는 가장 단순 구조
 * ========================================================= */
static void uart_send_dma_safe(const char *s)
{
  uint16_t len = (uint16_t)strlen(s);
  if (len == 0) return;

  if (len >= TXQ_SIZE) len = TXQ_SIZE - 1; // 너무 길면 자르기

  __disable_irq();

  if (tx_busy == 0)
  {
    /* 전송 중이 아니면 즉시 DMA 전송 시작 */
    tx_busy = 1;
    __enable_irq();

    HAL_UART_Transmit_DMA(&huart2, (uint8_t*)s, len);
    return;
  }
  else
  {
    /* 전송 중이면 “대기 1개”만 저장 */
    if (txq_len == 0)
    {
      memcpy(txq_buf, s, len);
      txq_buf[len] = 0;
      txq_len = len;
    }
    /* 이미 대기중(txq_len != 0)이면 이번 요청은 버림(단순 정책) */
    __enable_irq();
  }
}

/* =========================================================
 * 함수이름 : HAL_UART_TxCpltCallback
 * 함수기능 : TX DMA 전송 완료 시 HAL이 호출하는 콜백
 * 매개변수 : huart - 이벤트 UART 핸들
 * 반환값   : 없음
 * 동작개요 :
 *  - 대기 메시지(txq)가 있으면 이어서 전송
 *  - 없으면 tx_busy=0으로 해제
 * ========================================================= */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART2)
  {
    if (txq_len > 0)
    {
      uint16_t len = txq_len;
      txq_len = 0;

      /* 대기 메시지를 즉시 DMA로 전송 */
      HAL_UART_Transmit_DMA(&huart2, (uint8_t*)txq_buf, len);
      /* tx_busy는 유지(계속 전송 중) */
    }
    else
    {
      tx_busy = 0; /* 더 이상 보낼 것 없음 */
    }
  }
}

/* =========================================================
 * 함수이름 : trim_spaces
 * 함수기능 : 문자열 좌/우 공백 제거
 * 매개변수 : s - 수정될 문자열 버퍼
 * 반환값   : 없음
 * ========================================================= */
static void trim_spaces(char *s)
{
  /* 앞 공백 제거 */
  while (*s && isspace((unsigned char)*s))
    memmove(s, s + 1, strlen(s));

  /* 뒤 공백 제거 */
  size_t n = strlen(s);
  while (n > 0 && isspace((unsigned char)s[n - 1]))
  {
    s[n - 1] = 0;
    n--;
  }
}

/* =========================================================
 * 함수이름 : process_cmd
 * 함수기능 : 명령 해석 및 동작 수행
 * 매개변수 : cmd - 명령 문자열(수정됨: trim 적용)
 * 반환값   : 없음
 * 지원 명령 :
 *  - on
 *  - off
 *  - speed 0~100
 *  - help
 * ========================================================= */
static void process_cmd(char *cmd)
{
  trim_spaces(cmd);
  if (cmd[0] == 0) return;

  if (strcasecmp(cmd, "help") == 0)
  {
    uart_send_dma_safe("Commands: on | off | speed 0~100 | help\r\n");
    return;
  }

  if (strcasecmp(cmd, "on") == 0)
  {
    led_on = 1;
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
    uart_send_dma_safe("LED=ON\r\n");
    return;
  }

  if (strcasecmp(cmd, "off") == 0)
  {
    led_on = 0;
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    uart_send_dma_safe("LED=OFF\r\n");
    return;
  }

  if (strncasecmp(cmd, "speed", 5) == 0)
  {
    char *p = cmd + 5;
    while (*p && isspace((unsigned char)*p)) p++;

    int v = atoi(p);
    if (v < 0) v = 0;
    if (v > 100) v = 100;
    speed_val = v;

    char msg[64];
    snprintf(msg, sizeof(msg), "speed_val=%d\r\n", speed_val);
    uart_send_dma_safe(msg);
    return;
  }

  uart_send_dma_safe("Unknown cmd. Use: on | off | speed 0~100 | help\r\n");
}

/* =========================================================
 * 함수이름 : feed_rx_bytes
 * 함수기능 : DMA로 받은 바이트들을 1바이트씩 처리하여
 *          line_buf에 누적하고, 엔터(\r/\n)에서 명령 실행
 * 매개변수 : data - 수신 데이터 포인터
 *          len  - 수신 데이터 길이
 * 반환값   : 없음
 * 동작:
 *  - '\r' 또는 '\n' 만나면 한 줄 완성
 *  - 빈 줄이면 무시(프롬프트만)
 *  - 버퍼 초과 시 리셋 + 안내 메시지
 * ========================================================= */
static void feed_rx_bytes(const uint8_t *data, uint16_t len)
{
  static uint8_t prev_was_cr = 0;   // 직전 문자가 '\r'인지 기록

  for (uint16_t i = 0; i < len; i++)
  {
    char c = (char)data[i];

    // CRLF 중복 처리 방지: '\r' 다음에 오는 '\n'은 무시
    if (prev_was_cr && c == '\n')
    {
      prev_was_cr = 0;
      continue;
    }
    prev_was_cr = (c == '\r') ? 1 : 0;

    // 에코
    if (c != '\r' && c != '\n')
    	HAL_UART_Transmit(&huart2, (uint8_t*)&c, 1, 10);

    if (c == '\r' || c == '\n')
    {
      if (line_len == 0)
      {
        uart_send("> ");
        continue;
      }

      uart_send("\r\n");
      line_buf[line_len] = 0;
      process_cmd(line_buf);
      line_len = 0;
      uart_send("> ");
      continue;
    }

    if (line_len < (LINE_BUF_SIZE - 1))
      line_buf[line_len++] = c;
    else
    {
      line_len = 0;
      uart_send("\r\nLine too long. Reset.\r\n> ");
    }
  }
}


/* =========================================================
 * 함수이름 : HAL_UARTEx_RxEventCallback
 * 함수기능 : ReceiveToIdle DMA 수신 이벤트 콜백
 * 매개변수 : huart - 이벤트 발생 UART 핸들
 *            Size  - DMA 버퍼에 새로 들어온 바이트 수
 * 반환값   : 없음
 * 중요 포인트:
 *  - Size==0인 콜백이 들어올 수 있으므로 반드시 무시
 *  - 처리 후에는 ReceiveToIdle_DMA를 재시작해야 계속 수신됨
 * ========================================================= */
//void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
//{
//  if (huart->Instance == USART2)
//  {
//    /* ★중요: Size==0이면 처리하지 않음(콘솔 도배/오동작 방지) */
//    if (Size == 0)
//    {
//      /* 다음 수신은 이미 동작 중이거나, 상황에 따라 재시작 필요할 수 있으나
//         일반적으로 아래 재시작 로직은 Size>0 처리 후 호출하는 방식이 안정적입니다. */
//      return;
//    }
//
//    /* 새로 들어온 Size 바이트 처리 */
//    if (Size > 0)
//    	feed_rx_bytes(rx_dma_buf, Size);
//
//    /* 다음 수신 재시작(★중요) */
//    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, rx_dma_buf, RX_DMA_BUF_SIZE);
//
//    /* Half Transfer 인터럽트는 필요 없다면 끄는 것을 권장(콜백 과다 방지) */
//    __HAL_DMA_DISABLE_IT(huart2.hdmarx, DMA_IT_HT);
//  }
//}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
  if (huart->Instance == USART2)
  {
    if (Size > 0)
      feed_rx_bytes(rx_dma_buf, Size);

    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, rx_dma_buf, RX_DMA_BUF_SIZE);
    __HAL_DMA_DISABLE_IT(huart2.hdmarx, DMA_IT_HT);
  }
}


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
  MX_DMA_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  uart_send("\r\nUSART2 DMA (ReceiveToIdle) Example\r\n");
  uart_send("Commands: on, off, speed N\r\n> ");

  // IDLE 기반 DMA 수신 시작
  HAL_UARTEx_ReceiveToIdle_DMA(&huart2, rx_dma_buf, RX_DMA_BUF_SIZE);

  //- Half Transfer 인터럽트 끄면 쓸데없는 콜백이 줄임.
  __HAL_DMA_DISABLE_IT(huart2.hdmarx, DMA_IT_HT);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  /* 간단한 메인 루프 예시:
     - led_on==1일 때 speed_val에 따라 LED 깜빡임 속도 조절
     - led_on==0이면 LED OFF */
  static uint32_t t = 0;
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	    if (!led_on)
	    {
	      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
	      t = HAL_GetTick();
	    }
	    else
	    {
	      /* speed_val(0~100) → period(1000~100ms) */
	      uint32_t period = 1000 - (uint32_t)(speed_val * 9);
	      if (period < 50) period = 50;

	      if (HAL_GetTick() - t >= period)
	      {
	        t = HAL_GetTick();
	        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
	      }
	    }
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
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
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);
  /* DMA1_Stream6_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream6_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream6_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
