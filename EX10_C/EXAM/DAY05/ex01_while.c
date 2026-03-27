/************************************************************************
* Filename : ex01_while.c
* Description : 반복문 - while 
*				반복 횟수가 정해진 경우 & 정해지지 않은 경우
* 
*
* History : 2026.01.02 BY SHK
* Note
**************************************************************************/

#include <stdio.h>

int main(void)
{
	// 지역변수 선언 및 초기화
	int num = 1;
	const int LIMIT = 10;

	// 반복용 변수 초기화
	num = 1;

	while (num <= LIMIT)
	{
		printf("num = %d\n", num);
		//delay용 코드
		for (int i = 0; i < 100000000; i++) {}
		num++;
	}

	return 0;

}