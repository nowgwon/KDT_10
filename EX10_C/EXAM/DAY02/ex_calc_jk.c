// 라이브러리 로딩
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h> // 입출력 함수들


int main(void)
{	
	int a;
	int b;
	printf(" 계산 할 숫자를 입력하십시오 :\n");
	scanf("%d %d", &a, &b);


	printf("%d + %d = %d\n ", a, b, a + b);
	printf("%d - %d = %d\n ", a, b, a - b);
	printf("%d * %d = %d\n ", a, b, a * b);
	printf("%d / %d = %d\n ", a, b, a / b);
	printf("%d / %f = %f\n ", a, (float)b, a / (float)b);


	printf("%d을 %d로 나누면, \n", a, b);
	printf("몫은 %d이고, 나머지는 %d입니다.\n", a / b, a % b);


	return 0;
}