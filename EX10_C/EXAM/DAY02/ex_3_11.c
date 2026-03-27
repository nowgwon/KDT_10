// 라이브러리 로딩
#include <stdio.h> // 입출력 함수들
// 엔트리 포인트 함수 : OS에서 실행 시 호출하는 함수

#define MIN 60
#define HOUR MIN*60

int main(void)
{
	//지역변수 선언
	int dayInSec = 24 * HOUR; 
	int numOfDay = 10;
	int result = dayInSec * numOfDay;

	printf("%d day = %d sec\n", numOfDay, result);

	double pi = 3.141592;
	//double shortPi = (int)(pi * 1000) / 1000.0;
	double shortPi = (int)(pi * 1000 + 0.5 ) / 1000.0;
	printf("%lf\n",shortPi);
	printf("%5.3lf\n",shortPi);

	return 0;
}