// 라이브러리 로딩
#include <stdio.h> // 입출력 함수들
// 엔트리 포인트 함수 : OS에서 실행 시 호출하는 함수

int main(void)
{
	//지역변수 선언
	int a = 1000000;

	int result1 = a * a / a;
	int result2 = a / a * a;

	printf("%d * %d / %d = %d\n",a,a,a,result1);
	printf("%d * %d / %d = %d\n", a, a, a, result2);

	return 0;
}