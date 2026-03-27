/************************************************************************
* Filename : ex01_while.c
* Description : 반복문 - while
*				반복 횟수가 정해진 경우 & 정해지지 않은 경우
*
*
* History : 2026.01.02 BY SHK
* Note
**************************************************************************/

#include <stdio.h>
void ch4_26(void);

int main(void)
{
	int num;
	int sum = 0;

	printf("숫자를 입력하세요. (예:12345)>");
	scanf("%d", &num);

	while (num) {
		sum += num % 10;
		printf("sum=%3d num=%d\n", sum, num);

		num /= 10; 
	}

	printf("각 자리수의 합 :%d\n", sum);
	ch4_26();

	return 0;
}

void ch4_26(void)
{
	// sum - 0 이 아니라 sum = 0 으로 수정해야 합니다.
	int sum = 0, i = 0;

	// sum에 i를 1씩 증가시키며 더하고, 그 합이 100 이하일 때까지 반복
	while ((sum += ++i) <= 100) {
		printf("%d - %d \n", i, sum);
	}

}