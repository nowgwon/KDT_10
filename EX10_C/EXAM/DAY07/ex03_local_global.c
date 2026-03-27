/************************************************************************
* Filename : ex03_local_global.c
* Description : 변수 - 전역변수와 지역변수 
* Author  : JK
* History : 2026.01.06
* Note
**************************************************************************/

#include <stdio.h>

// -------------------------------------------------------
// Global Variable & Constant
// --------------------------------------------------------
int				gMax = 1000;
const int	   G_MIN = 10;
char           test = 'A';

// -------------------------------------------------------
// Entry Point Function : OS에서 호출되는 함수 
// --------------------------------------------------------
int main(void) 
{	
	// 지역변수 
	int gMax = 9;

	{
		int x = 10, y = 20;
		int iValue = 2000;
		
		printf("x = %d, y= %d, iValue = %d, gMax = %d\n", x, y, iValue, gMax);

	}
	// main 함수 : 전역변수, 상수, 지역변수 접근  전역변수 지역변수 변수명 동일한 경우 지역변수가 우선 
	printf("[메인] gMax = %d, G_MIN = %d\n", gMax, G_MIN);

	// main 함수 : 다른 블록 안의 지역변수 접근 불가
	// printf("[메인] x = %d, y= %d\n"x, y);
	printf("[메인] test = %d\n", test);

	int test = 77;
	printf("[메인] test = %d\n", test);

	return 0;
}