// 라이브러리 로딩
#include <stdio.h> // 입출력 함수들
// 엔트리 포인트 함수 : OS에서 실행 시 호출하는 함수

int main(void)
{
	//지역변수 선언
	char a = 'a';
	char d = 'd';

	char zero = '0';
	char two = '2';

	printf("'%c' - '%c' = %d\n", d, a, d - a);
	printf("'%c' - '%c' = %d\n", two, zero, two - zero);
	printf("'%c' =%d\n", a,a);
	printf("'%c' =%d\n", d, d);
	printf("'%c' =%d\n", zero, zero);
	printf("'%c' =%d\n", two, two);

	return 0;
}