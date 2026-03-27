// 라이브러리 로딩
#include <stdio.h> // 입출력 함수들
// 엔트리 포인트 함수 : OS에서 실행 시 호출하는 함수

int main(void)
{
	//지역변수 선언
	long long a = 1000000 * 1000000;
	long long b = 1000000 * 1000000LL;

	printf("a=%lld\n", a);
	printf("b=%lld\n", b);

	return 0;
}