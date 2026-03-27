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
	int num, sum = 0, flag = 1;

	// 반복용 변수 초기화
	printf("합계 계산용 숫자 입력(단, 0 입력 시 종료");
	
	while (flag)
	{
		printf(">>");
		scanf("%d", &num);
		
		if (num)
			sum += num;
		else
			flag = 0;
		// 삼항연산자/조건연산자 : (조건식) ? 참 : 거짓;
		(num != 0) ? sum = sum + num : flag = 0;

	}
	printf("총합 : %d\n", sum);

	return 0;
}