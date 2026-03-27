/* =====================================================
 * custom_tim.h
 * - 매크로 상수 : TIMER3에 대한 설정값들 정의
 * - 사용자 함수 : 원하는 지점에서 ARR값 변경 설정 함수
 * ===================================================== */

#ifndef INC_CUSTOM_TIM_H_
#define INC_CUSTOM_TIM_H_

#include "stm32f4xx_hal.h"

extern TIM_HandleTypeDef htim3; // htim6 -> htim3으로 변경

/* ================================
 * Timer Clock Definition
 * ================================ */
#define TIM3_CLK_HZ        84000000UL    // TIM3 input clock (84 MHz)

/* ================================
 * Tick Configuration
 * ================================ */
#define TIM3_TICK_HZ       10000UL        // 10 kHz tick (0.1 ms 단위)
#define TIM3_TICK_US       100            // 100 us per tick

/* ================================
 * Prescaler / ARR Calculation
 * ================================ */
#define TIM3_PSC   			((TIM3_CLK_HZ / TIM3_TICK_HZ) - 1) // 결과: 8399

/* ---- 1 second period ---- */
#define TIM3_1S_ARR   		((TIM3_TICK_HZ * 1) - 1)           // 결과: 9999

/* ---- Optional: other periods ---- */
#define TIM3_500MS_ARR 		((TIM3_TICK_HZ / 2) - 1)           // 결과: 4999
#define TIM3_100MS_ARR 		((TIM3_TICK_HZ / 10) - 1)
#define TIM3_10MS_ARR  		((TIM3_TICK_HZ / 100) - 1)

// =====================================================
// 함수기능 : 실행 중인 TIM3 타이머를 잠시 멈춘 뒤,
//          ARR(주기)을 변경하고 즉시 새 주기로 다시 시작하는 함수
// =====================================================
void TIM3_SetPeriod(uint32_t arr);

#endif /* INC_CUSTOM_TIM_H_ */
