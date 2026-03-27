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

#define printf_int(x) printf(#x"=%d\n", x)
#define printf_txt(txt) printf(#txt "\n")

int main(void) {
	int x = 5, y = 7;

	printf_int(x);
	printf_int(y);
	printf_int(x+y);
	printf_int(x+y-2);
	printf_txt(

	);
	return 0;
}
