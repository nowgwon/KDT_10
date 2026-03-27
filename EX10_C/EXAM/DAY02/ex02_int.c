/************************************************************************
* Filename : ex01_int.c
* Description : C언어에서 자료형별 사용 메모리 크기 확인
* History : 2025.12.29 BY SHK
* Note
**************************************************************************/
// 라이브러리 로딩
#include <stdio.h> //입출력 함수들
#include <limits.h> //자료형 최소/최댓값

// 엔트리 포인트 함수 : OS에서 실행 시 호출하는 함수

int main(void)
{
	printf("-----------------------------\n");
	printf("[정수형 타입의 값 범위 체크]\n");
	printf("-----------------------------\n");

	printf("short 타입 :%d ~ %d\n", SHRT_MIN, SHRT_MAX);
	printf("u short 타입 : 0 ~ %d, %hu\n\n", USHRT_MAX, USHRT_MAX);

	printf(" int 타입 :%d ~ %d\n", INT_MIN, INT_MAX);
	printf("u int 타입 : 0 ~ %d, %u\n\n", UINT_MAX, UINT_MAX);
	
	printf(" LONG 타입 :%ld ~ %ld\n", LONG_MIN, LONG_MAX);
	printf("u LONG 타입 : 0 ~ %lu\n\n", ULONG_MAX);

	printf(" LONG LONG 타입 :%lld ~ %lld\n", LLONG_MIN, LLONG_MAX);
	printf("u LONG LONG 타입 : 0 ~ %llu\n\n", ULLONG_MAX);

	return 0;
}