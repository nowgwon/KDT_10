// 라이브러리 로딩
#include <stdio.h> // 입출력 함수들

int main(void)
{
	int x= 10, y = 8;

	printf("%d을 %d로 나누면, \n", x, y);
	printf("몫은 %d이고, 나머지는 %d입니다.\n", x / y, x % y);

	printf("%3d %% %2d = %2d\n", x, y, x % y);
	printf("%3d %% %2d = %2d\n", x, -y, x % -y);
	printf("%3d %% %2d = %2d\n", -x, y, -x % y);
	printf("%3d %% %2d = %2d\n", -x, -y, -x % -y);

	return 0;
}