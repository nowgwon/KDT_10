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
#define LINE_BUF_SIZE 128

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

static uint8_t rx_ch;               			// 1바이트 수신 버퍼
static char    line_buf[LINE_BUF_SIZE];
static volatile uint16_t line_len = 0;

static int led_on = 0;
static int speed_val = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static void uart_send(const char *s)
{
  HAL_UART_Transmit(&huart2, (uint8_t*)s, (uint16_t)strlen(s), 100);
}

static void trim_spaces(char *s)
{
  while (*s && isspace((unsigned char)*s)) memmove(s, s+1, strlen(s));
  size_t n = strlen(s);
  while (n > 0 && isspace((unsigned char)s[n-1])) { s[n-1] = 0; n--; }
}

static void process_cmd(char *cmd)
{
  trim_spaces(cmd);
  if (cmd[0] == 0) return;

  if (strcasecmp(cmd, "on") == 0)
  {
    led_on = 1;
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
    uart_send("LED=ON\r\n");
    return;
  }
  if (strcasecmp(cmd, "off") == 0)
  {
    led_on = 0;
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    uart_send("LED=OFF\r\n");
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
    uart_send(msg);
    return;
  }

  uart_send("Unknown cmd. Use: on | off | speed 0~100\r\n");
}

/* =========================================================
 * 함수이름 : HAL_UART_RxCpltCallback
 * 함수기능 : UART 인터럽트(Receive_IT)로 1바이트 수신이 완료되면
 *          HAL 라이브러리가 자동으로 호출하는 콜백 함수
 * 매개변수 : huart - 어떤 UART에서 이벤트가 발생했는지 알려주는 핸들
 * 반환값   : 없음(void)
 * 동작개요 :
 *  - USART2로 들어온 문자를 1바이트씩 처리
 *  - 입력 문자를 에코로 다시 출력
 *  - '\r' 또는 '\n'(Enter)을 만나면 한 줄 완성 → process_cmd() 실행
 *  - 버퍼가 넘치면 리셋하고 경고 메시지 출력
 *  - 마지막에 반드시 HAL_UART_Receive_IT()로 다음 수신을 재시작해야 함
 * ========================================================= */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  /* 여러 UART를 쓰는 프로젝트일 수 있으므로, 어떤 UART에서 콜백이 들어왔는지 먼저 확인 */
  if (huart->Instance == USART2)
  {
    /* rx_ch는 전역(또는 static) 1바이트 수신 버퍼
       HAL_UART_Receive_IT(&huart2, &rx_ch, 1)에서 채워진 값이 여기로 들어옴 */
    uint8_t ch = rx_ch;

    /* ---------------------------------------------------------
     * 1) 에코(Echo)
     *    사용자가 입력한 문자를 그대로 다시 출력하여
     *    터미널에서 입력이 보이게 함
     * --------------------------------------------------------- */
    HAL_UART_Transmit(&huart2, &ch, 1, 10);

    /* ---------------------------------------------------------
     * 2) Enter(줄 끝) 처리: '\r' 또는 '\n'
     *    - 줄이 끝났다고 판단 → line_buf에 모아둔 문자열을 명령 처리
     * --------------------------------------------------------- */
    if (ch == '\r' || ch == '\n')
    {
      /* 보기 좋게 줄바꿈 출력 */
      uart_send("\r\n");

      /* 실제로 입력된 문자가 있을 때만 명령 처리 */
      if (line_len > 0)
      {
        /* C 문자열 종료를 위해 '\0' 추가 */
        line_buf[line_len] = 0;

        /* 한 줄 명령 처리 (예: on / off / speed 30) */
        process_cmd(line_buf);

        /* 다음 줄 입력을 위해 길이 초기화 */
        line_len = 0;
      }

      /* 프롬프트 출력 */
      uart_send("> ");
    }
    else
    {
      /* ---------------------------------------------------------
       * 3) 일반 문자 처리: 버퍼에 누적
       *    - 마지막 1칸은 '\0' 넣기 위해 남겨둠
       * --------------------------------------------------------- */
      if (line_len < LINE_BUF_SIZE - 1)
      {
        /* 입력 문자를 line_buf에 저장하고 길이 증가 */
        line_buf[line_len++] = (char)ch;
      }
      else
      {
        /* 버퍼 오버플로우 방지: 너무 길면 초기화 */
        line_len = 0;
        uart_send("\r\nLine too long. Reset.\r\n> ");
      }
    }

    /* ---------------------------------------------------------
     * 4) 다음 1바이트 수신 재시작 (★중요)
     *    - 이 호출이 없으면 다음 문자 인터럽트 수신이 계속되지 않음
     * --------------------------------------------------------- */
    HAL_UART_Receive_IT(&huart2, &rx_ch, 1);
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
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  uart_send("\r\nUSART2 Interrupt Example\r\n");
  uart_send("Commands: on, off, speed N\r\n> ");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  // 인터럽트 수신 시작
  HAL_UART_Receive_IT(&huart2, &rx_ch, 1);

  while (1)
  {
    /* USER CODE END WHILE */
	    /* -----------------------------------------------------------
	     * LED 상태 제어 (Non-blocking 방식)
	     *  - led_on == 1  → 1초마다 LED 토글(깜빡임)
	     *  - led_on == 0  → LED 항상 OFF
	     *  - HAL_GetTick() : 시스템 시간(ms 단위)
	     * ----------------------------------------------------------- */

	    static uint32_t t = 0;   // 마지막 토글(또는 초기화) 시각 저장용(ms)

	    /* -----------------------------------------------------------
	     * LED OFF 상태
	     * ----------------------------------------------------------- */
	    if (led_on == 0)
	    {
	      // LED를 항상 꺼진 상태로 유지
	      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

	      // 현재 시간을 기준으로 다시 시작하도록 기준 시간 갱신
	      // 다음에 ON 되었을 때 즉시 토글되지 않도록 함
	      t = HAL_GetTick();
	    }

	    /* -----------------------------------------------------------
	     * LED ON 상태 → 1초마다 깜빡이기
	     * ----------------------------------------------------------- */
	    else
	    {
	      // 현재 시간 - 이전 시간 >= 1000ms 이면
	      // → 1초가 지났다는 의미
	      if (HAL_GetTick() - t >= 1000)  // 1000ms = 1초
	      {
	        // 기준 시간 업데이트
	        t = HAL_GetTick();

	        // LED 상태 반전 (ON ↔ OFF)
	        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
	      }
	    }
    /* USER CODE BEGIN 3 */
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
