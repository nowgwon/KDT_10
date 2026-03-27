/************************************************************************
* Filename : ex05_sign_op.c
* Description : 산술연산
*				2단계 형변환 후 연산 수행
*				- 자동형 변환 : 타입 맞추기 위한 형변환
*				- 타입별 기본 타입으로 변환 : 동일 타입의 경우
*				연산 데이터와 연산 결과 데이터 타입 동일함!
* History : 2025.12.29 BY SHK
* Note
**************************************************************************/

#include <stdio.h>
#include <string.h>



int main(void) {
	char str[] = "abc";

	printf("\"abc\"==\"abc\" ? %d\n","abc"=="abc");
	printf("  str==\"abc\" ? %d\n", str == "abc");
	printf("strcmp(str, \"abc\") ? %d\n", strcmp(str, "abc"));
	printf("strcmp(str, \"abb\") ? %d\n", strcmp(str, "abb"));
	printf("strcmp(str, \"abd\") ? %d\n", strcmp(str, "abd"));

	return 0;
}