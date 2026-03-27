/************************************************************************
* Filename : ex2_sign_op.c
* Description : 산술연산
*				2단계 형변환 후 연산 수행
*				- 자동형 변환 : 타입 맞추기 위한 형변환
*				- 타입별 기본 타입으로 변환 : 동일 타입의 경우
*				연산 데이터와 연산 결과 데이터 타입 동일함!
* History : 2025.12.29 BY SHK
* Note
**************************************************************************/

#include <stdio.h>

int main(void) {

	int a = 5;
	int b = 3;
	int result;

	printf("단독 증감연산자 수행 : num1 %d, num2 %d\n", num1, num2);
	num1 = 5, num2 = 0;

	num2 = num1++;

	printf("함수내 증감연산자 수행 : num1 %d, num2 %d\n", num1, num2);

	return 0;
}