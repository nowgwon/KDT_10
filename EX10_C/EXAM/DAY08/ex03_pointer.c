/************************************************************************
* Filename : ex03_pointer.c
* Description : 포인터 변수의 값 읽기/쓰기
*				=> * 포인트의 위치
*					L-value / R-value
* Author  : JK
* History : 2026.01.07
* Note
**************************************************************************/

#include <stdio.h>
int main(void)
{
	// 변수 선언 및 초기화
	long long value = 127;  // 데이터 저장 변수 선언 + 초기화
	long long* p = &value;  // 데이터 주소 저장 변수 선언 

	// 증감연산자 & 포인터 : 주소 증감 
	printf("p : 0x%p, %llu\n", p, (unsigned long long)p);
	p++;
	printf("p : 0x%p, %llu\n", p, (unsigned long long)p);
	++p;
	printf("p : 0x%p, %llu\n\n", p, (unsigned long long)p);

	p = p + 1;
	printf("p : 0x%p, %llu\n\n", p, (unsigned long long)p);

	//
	p--;
	printf("p : 0x%p, %llu\n", p, (unsigned long long)p);
	--p;
	printf("p : 0x%p, %llu\n", p, (unsigned long long)p);

	return 0;
}