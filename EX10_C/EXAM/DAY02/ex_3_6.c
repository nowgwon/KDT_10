/************************************************************************
* Filename : ex07_op.c
* Description : 산술연산
*				2단계 형변환 후 연산 수행
*				- 자동형 변환 : 타입 맞추기 위한 형변환
*				- 타입별 기본 타입으로 변환 : 동일 타입의 경우
*				연산 데이터와 연산 결과 데이터 타입 동일함!
* History : 2025.12.29 BY SHK
* Note
**************************************************************************/

// 라이브러리 로딩
#include <stdio.h> // 입출력 함수들
#include <limits.h> // 정수형 타입의 최대/최소값 상수 
// 엔트리 포인트 함수 : OS에서 실행 시 호출하는 함수

int main(void)
{
	//지역변수 선언
	int a = 10;
	int b = 4;

	printf("%d + %d = %d\n ", a, b, a + b);
	printf("%d - %d = %d\n ", a, b, a - b);
	printf("%d * %d = %d\n ", a, b, a * b);
	printf("%d / %d = %d\n ", a, b, a / b);

	printf("%d / %f = %f\n ", a, (float)b, a / (float)b);

	int a = 1000000;
	int b = 2000000;

	long long c = a * b;

	printf("c=%d\n", c);

	return 0;
}