/************************************************************************
* Filename : ex10_switch_case.c
* Description : switch - case 다중조건 처리문
*				if - else if - else 동일 가능
*				제약조건 => 정수, 상수만 가능함!!!
* History : 2025.12.31 BY SHK
* Note
**************************************************************************/

#include <stdio.h>

//====================
// 엔트리포인트 함수 
// [실습] 달을 입력 받아서 계졀 출력하기
// 
//====================
int main(void) {

	// 지역변수 선언 및 초기화
	int month = 0;

	// 월 입력 받기
	printf("몇 월 인가요? : ");
	if (scanf("%d", &month) != 1)
	{
		printf("입력이 올바르지 않습니다.");
		return 0;					// 종료 
		switch (month)
		{
		case 12:
		case 11:
		case 10:printf("현재 계절은 겨울입니다."); break;
		case 9:
		case 8:
		case 7:printf("현재 계절은 가을입니다."); break;
		case 6:
		case 5:
		case 4:printf("현재 계절은 여름입니다."); break;
		case 3:
		case 2:
		case 1:printf("현재 계절은 봄입니다."); break;
		}
		// 출력
		return 0;
	}
}
