/************************************************************************
* Filename : ex07_goto.c
* Description : 반복문 - while
*				반복코드 수행 후에 조건 검사진행
*				반드시 코드 수행이 1회 진행됨!!
*
* History : 2026.01.02 BY SHK
* Note
**************************************************************************/

#include <stdio.h>			// C언어 표준입출력 라이브러리



int add(int x, int y);
int sub(int x, int y);
void multi(int x, int y);

int main(void)
{
	// 지역변수 선언 및 초기화
	int num1 = 0, num2 = 10;

	// 함수호출
	int result = add(num1, num2);

	printf("add => %d\n", result);
	printf("sub => %d\n", sub(num1, num2) );

	multi(num1, num2);
	return 0;
}

// ------------------------------------------
// USER Define Function
// -------------------------------------------
// 함수이름 : 
// 함수기능 : 2개 정수 덧셈 후 반환 
// 매개변수 : int x, int y 
// 반 환 값 : int 
int add(int x, int y)
{
	return x + y;
}

// ------------------------------------------
// USER Define Function
// -------------------------------------------
// 함수이름 : sub
// 함수기능 : 2개 정수 덧셈 후 반환 
// 매개변수 : int x, int y 
// 반 환 값 : int 
int sub(int x, int y)
{
	return x - y;
}

// ------------------------------------------
// USER Define Function
// -------------------------------------------
// 함수이름 : sub
// 함수기능 : 2개 정수 곱셈 후 반환 
// 매개변수 : int x, int y 
// 반 환 값 : int 
void multi(int x, int y)
{
	printf("%d x %d = %d\n", x, y, x * y); //반환 안함 
}
