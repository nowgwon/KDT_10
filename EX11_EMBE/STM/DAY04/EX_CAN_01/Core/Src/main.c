
//폴더 하이라이트
//STM32 기반 CLI 시스템 소스 코드로, on/off/speed 명령어 처리와 DMA 기반 실시간 UART 통신 기능이 구현되어 있습니다.

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : STM32F446RE CAN1 (PA11/PA12) + SN65HVD230
  *                   - 2보드 CAN 통신 예제
  *                   - 인터럽트 기반 수신(RX FIFO0)
  *                   - printf(UART2 VCP)로 수신 프레임 출력
  *
  * 사용 방법:
  *  - 보드 2개를 CANH/CANL/GND로 연결하고(종단저항 120Ω 양끝 2개)
  *  - 각각 이 main.c를 올린 뒤, NODE_ID만 다르게 설정
  *    예) 보드1 NODE_ID=1, 보드2 NODE_ID=2
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* ===========================
 * 노드 ID 설정 (보드마다 다르게!)
 *  - 보드 A: 1
 *  - 보드 B: 2
 * =========================== */
#define NODE_ID  1

/* 송신 주기(ms) */
#define TX_PERIOD_MS  200

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
CAN_HandleTypeDef hcan1;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* CAN TX/RX 헤더/데이터 */
static CAN_TxHeaderTypeDef txHeader;
static uint32_t            txMailbox;
static uint8_t             txData[8];

static CAN_RxHeaderTypeDef rxHeader;
static uint8_t             rxData[8];

/* 송신 ID: 노드마다 다르게 */
static uint16_t MY_TX_ID    = 0x123;
static uint16_t EXPECT_RX_A = 0x123;
static uint16_t EXPECT_RX_B = 0x321;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN1_Init(void);
static void MX_USART2_UART_Init(void);

/* USER CODE BEGIN PFP */
static void CAN_FilterAllPass_Init(void);
static void CAN_Start_And_EnableIRQ(void);
static void CAN_Send_8bytes(uint16_t std_id, const uint8_t d[8]);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* =========================================================
 * printf를 UART2(VCP)로 보내기 위한 리타게팅
 *  - newlib 기준 __io_putchar 사용
 *  - CubeIDE 설정에 따라 _write를 쓰는 프로젝트도 있음
 * ========================================================= */
int __io_putchar(int ch)
{
  uint8_t c = (uint8_t)ch;
  HAL_UART_Transmit(&huart2, &c, 1, 100);
  return ch;
}

/* =========================================================
 * 함수이름 : CAN_FilterAllPass_Init
 * 함수기능 : 모든 CAN ID 수신 허용(ALL PASS) 필터 설정
 * ========================================================= */
static void CAN_FilterAllPass_Init(void)
{
  CAN_FilterTypeDef filter = {0};

  filter.FilterBank = 0;
  filter.FilterMode = CAN_FILTERMODE_IDMASK;
  filter.FilterScale = CAN_FILTERSCALE_32BIT;

  /* ID/MASK = 0 → 모두 통과 */
  filter.FilterIdHigh = 0x0000;
  filter.FilterIdLow  = 0x0000;
  filter.FilterMaskIdHigh = 0x0000;
  filter.FilterMaskIdLow  = 0x0000;

  filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
  filter.FilterActivation = ENABLE;

  /* CAN2가 없는 경우 큰 의미는 없지만 관례로 14 사용 */
  filter.SlaveStartFilterBank = 14;

  if (HAL_CAN_ConfigFilter(&hcan1, &filter) != HAL_OK)
  {
    Error_Handler();
  }
}

/* =========================================================
 * 함수이름 : CAN_Start_And_EnableIRQ
 * 함수기능 : CAN 시작 + RX FIFO0 인터럽트 활성화
 * ========================================================= */
static void CAN_Start_And_EnableIRQ(void)
{
  CAN_FilterAllPass_Init();

  if (HAL_CAN_Start(&hcan1) != HAL_OK)
    Error_Handler();

  /* RX FIFO0에 메시지가 들어오면 인터럽트 발생 */
  if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
    Error_Handler();
}

/* =========================================================
 * 함수이름 : CAN_Send_8bytes
 * 함수기능 : 표준 ID, 8바이트 데이터 송신
 * ========================================================= */
static void CAN_Send_8bytes(uint16_t std_id, const uint8_t d[8])
{
  txHeader.StdId = std_id;
  txHeader.ExtId = 0;
  txHeader.IDE   = CAN_ID_STD;
  txHeader.RTR   = CAN_RTR_DATA;
  txHeader.DLC   = 8;
  txHeader.TransmitGlobalTime = DISABLE;

  if (HAL_CAN_AddTxMessage(&hcan1, &txHeader, (uint8_t*)d, &txMailbox) != HAL_OK)
  {
    /* 송신 메일박스가 꽉 찬 경우 등 */
    printf("[TX] AddTxMessage FAIL\r\n");
  }
}

/* =========================================================
 * 콜백: RX FIFO0에 메시지가 들어오면 호출됨
 * ========================================================= */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  if (hcan->Instance != CAN1) return;

  if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rxHeader, rxData) != HAL_OK)
    return;

  /* 수신 로그 출력 */
  printf("[RX] ID=0x%03lX DLC=%lu Data=",
         (unsigned long)rxHeader.StdId,
         (unsigned long)rxHeader.DLC);

  for (uint8_t i = 0; i < rxHeader.DLC; i++)
    printf("%02X ", rxData[i]);

  printf("\r\n");

  /* 수신되면 LED 토글(상태 확인용) */
  HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
}

/* (선택) CAN 에러 발생 시 콜백 (원하면 NVIC/Notification 추가) */
/* void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
  printf("[CAN ERR] ESR=0x%08lX\r\n", (unsigned long)HAL_CAN_GetError(hcan));
} */

/* USER CODE END 0 */

int main(void)
{
  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_CAN1_Init();

  /* USER CODE BEGIN 2 */

  /* 노드별 송신 ID 설정 */
  if (NODE_ID == 1)
    MY_TX_ID = 0x123;   /* 보드 A */
  else
    MY_TX_ID = 0x321;   /* 보드 B */

  printf("\r\n=== CAN1 IRQ RX + printf Demo ===\r\n");
  printf("NODE_ID=%d  MY_TX_ID=0x%03X\r\n", NODE_ID, MY_TX_ID);
  printf("CAN pins: PA11=RX, PA12=TX\r\n");
  printf("Make sure: CANH-CANH, CANL-CANL, GND-GND, 120ohm at both ends\r\n\r\n");

  CAN_Start_And_EnableIRQ();

  /* 초기 데이터 */
  uint8_t cnt = 0;
  uint32_t last = HAL_GetTick();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* 주기 송신 */
    if (HAL_GetTick() - last >= TX_PERIOD_MS)
    {
      last = HAL_GetTick();

      txData[0] = (uint8_t)NODE_ID;
      txData[1] = cnt++;
      txData[2] = 0x11;
      txData[3] = 0x22;
      txData[4] = 0x33;
      txData[5] = 0x44;
      txData[6] = 0x55;
      txData[7] = 0x66;

      CAN_Send_8bytes(MY_TX_ID, txData);

      printf("[TX] ID=0x%03X Data=%02X %02X %02X %02X %02X %02X %02X %02X\r\n",
             MY_TX_ID,
             txData[0], txData[1], txData[2], txData[3],
             txData[4], txData[5], txData[6], txData[7]);
    }

    /* 메인 루프에서 다른 작업 가능 */
  }
  /* USER CODE END WHILE */
}

void SystemClock_Config(void)
{
  /* CubeMX가 생성한 코드 사용 권장 */
}

static void MX_CAN1_Init(void)
{
  /* CubeMX가 생성한 코드 사용 권장 */
}

static void MX_USART2_UART_Init(void)
{
  /* CubeMX가 생성한 코드 사용 권장 */
}

static void MX_GPIO_Init(void)
{
  /* CubeMX가 생성한 코드 사용 권장 */
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
