/* =====================================================
 * custom_tim.h
 * - 매크로 상수 : TIMER6에 대한 설정값들 정의
 * - 사용자 함수 : 원하는 지점에서 ARR값 변경 설정 함수
 * ===================================================== */

#ifndef INC_CUSTOM_TIM_H_
#define INC_CUSTOM_TIM_H_

#include "stm32f4xx_hal.h"

extern TIM_HandleTypeDef htim6;

/* ================================
 * Timer Clock Definition
 * ================================ */
#define TIM6_CLK_HZ        84000000UL    // TIM6 input clock (84 MHz)

/* ================================
 * Tick Configuration
 * ================================ */
#define TIM6_TICK_HZ       10000UL        // 10 kHz tick (0.1 ms)
#define TIM6_TICK_US       100            // 100 us per tick

/* ================================
 * Prescaler / ARR Calculation
 * ================================ */
#define TIM6_PSC   			((TIM6_CLK_HZ / TIM6_TICK_HZ) - 1)

/* ---- 1 second period ---- */
#define TIM6_1S_ARR   		((TIM6_TICK_HZ * 1) - 1)

/* ---- Optional: other periods ---- */
#define TIM6_500MS_ARR 		((TIM6_TICK_HZ / 2) - 1)
#define TIM6_100MS_ARR 		((TIM6_TICK_HZ / 10) - 1)
#define TIM6_10MS_ARR  		((TIM6_TICK_HZ / 100) - 1)

// =====================================================
// 함수기능 : 실행 중인 TIM6 타이머를 잠시 멈춘 뒤,
//          ARR(주기)을 변경하고 즉시 새 주기로 다시 시작하는 함수
// =====================================================
void TIM6_SetPeriod(uint32_t arr);

#endif /* INC_CUSTOM_TIM_H_ */
