/*===========================================
* FILE NAME : ex01_define.c
* DESCRIPTION : #define 전처리기
*				#연산자 -> 매개변수의 문자열 치환
*				#연산자 -> 매개변수의 문자열 치환 -> 동적 식별자 문자열 생성
*
* Author : JK
* DATE : 2026-01-14
===========================================*/

// ==========================================
// Libaray
// ==========================================
#include <stdio.h>

// ==========================================
// Entropy
// ==========================================

#define CURRENCY_KR "won"
#define CURRENCY_kr CURRENCY_KR
#define CURRENCY_US "dollar"
#define CURRENCY_us CURRENCY_US

#define DATE_FORMAT_KR "YYYY/MM/DD"
#define DATE_FORMAT_US "MM/DD/YY"

#define call(fn, na) get_ ## fn ## _ ## na ## ()
#define getCurrency(na) CURRENCY_ ## na

void get_dateFormat_kr(void) {
	printf("get_dateFormat_kr() :%s\n",  DATE_FORMAT_KR);
}
void get_dateFormat_us(void) {
	printf("get_dateFormat_kr() :%s\n",  DATE_FORMAT_US);
}

int main(void) {
	call(dateFormat, kr); // get_dateFormat_kr();
	call(dateFormat, us); // get_dateFormat_us();
	printf("currency of %s : %s\n", "KR", getCurrency(KR));
	printf("currency of %s : %s\n", "us", getCurrency(us));

	return 0;

}