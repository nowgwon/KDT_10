/************************************************************************
* Filename : ex04_while.c
* Description : 반복문 - while
*				반복코드 수행 후에 조건 검사진행
*				반드시 코드 수행이 1회 진행됨!!
* 
* History : 2026.01.02 BY SHK
* Note
**************************************************************************/

#include <stdio.h>			// C언어 표준입출력 라이브러리
#include <stdlib.h>			// C언어 표준라이브러리
#include <time.h>			// C언어 시간관련 라이브러리

// -------------------------------------------
// [실습] up/down 게임 만들기
// - 프로그램 지정 숫자 준비
// - 사용자가 입력한 숫자
// - 입력 숫자와 지정 숫자 비교해서
//
//
// --------------------------------------------
int main(void)
{
	const int TARGET = 63;
	int user = 0;

	// 프로그램 안내 메시지 출력
	printf("Up-Down Game");
	do {
		printf("0~100 범위의 정수 1개 입력:");
		scanf("%d", &user);
		if (user > TARGET)
			printf("Down number!");
		else if (user < TARGET)
			printf("up number!");
	} while (TARGET != user);

	printf("Bing GO~!!\nGAME END");

	return 0;
}