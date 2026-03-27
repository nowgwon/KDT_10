/************************************************************************
* Filename : ex2_sign_op.c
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

	//지역변수 선언 및 초기화
	int n1 = 10, n2 = 20;
	float f1 = 0.1f, f2 = 20.0f;
	double d1 = 0.1, d2 = (double)f2;

	printf("%d > %d : %d\n", n1, n2, n1 > n2);
	printf("%d < %d : %d\n", n1, n2, n1 > n2);
	printf("%d >= %d : %d\n", n1, n2, n1 >= n2);
	printf("%d <= %d : %d\n", n1, n2, n1 <= n2);
	printf("%d == %d : %d\n", n1, n2, n1 == n2);
	printf("%d != %d : %d\n", n1, n2, n1 != n2);
	printf("\n");
	printf("%f > %f : %d\n", f1, f2, f1 > f2);
	printf("%f < %f : %d\n", f1, f2, f1 > f2);
	printf("%f >= %f : %d\n", f1, f2, f1 >= f2);
	printf("%f <= %f : %d\n", f1, f2, f1 <= f2);
	printf("%f == %f : %d\n", f1, f2, f1 == f2);
	printf("%f != %f : %d\n", f1, f2, f1 != f2);
	printf("\n");
	printf("%f > %f : %d\n", d1, d2, d1 > d2);
	printf("%f < %f : %d\n", d1, d2, d1 > d2);
	printf("%f >= %f : %d\n", d1, d2, d1 >= d2);
	printf("%f <= %f : %d\n", d1, d2, d1 <= d2);
	printf("%f == %f : %d\n", d1, d2, d1 == d2);
	printf("%f != %f : %d\n", d1, d2, d1 != d2);

	return 0;
}