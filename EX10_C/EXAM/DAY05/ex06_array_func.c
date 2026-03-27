/************************************************************************
* Filename : ex06_array.c
* Description : 입력받은 값으로 배열 초기화
*				합계, 평균 계산 출력
* History : 2026.01.02 BY LJK
* Note
**************************************************************************/

#include <stdio.h>			// C언어 표준입출력 라이브러리

// ------------------------------------------
// USER Define Function
// -------------------------------------------
// 함수이름 : printArray
// 함수기능 : 배열의 원소들을 출력해주는 함수 
// 매개변수 : int arr[], 원소개수 nLen
// 반 환 값 : void
void printArray(int arr[], int nLen)
{
	for (int idx = 0; idx < nLen; idx++)
		printf("%d요소 - %d\n", idx, arr[idx]);
}

// ------------------------------------------
// USER Define Function
// -------------------------------------------
// 함수이름 : getsum
// 함수기능 : 배열의 원소에 대한 합계 계산 후 반환 
// 매개변수 : int arr[], 원소개수 nLen
// 반 환 값 : int
int getSum(int arr[], int nLen)
{
	int sum = 0;
	for (int idx = 0; idx < nLen; idx++)
		sum += arr[idx];
	return sum;
}
int main(void)
{
	// 선언 및 초기화
	int score[5] = { 0 };
	int sum = 0;
	float avg = 0;
	const int LEN = sizeof(score) / sizeof(score[0]);

	// 배열 값 입력 받아서 저장
	for (int idx = 0; idx < LEN; idx++)
	{
		printf("%d번 원소 입력:", idx);
		scanf("%d", &score[idx]);
	}
	//배열 값 확인 => 원소값 출력해주는 함수 
	for (int idx = 0; idx < LEN; idx++)
	{
		printf("%d번 원소 확인:", idx, score[idx]);
	}
	// 합계 => 원소의 합계 계산 후 반환해주는 함수 
	for (int idx = 0; idx < LEN; idx++)
	{
		sum += score[idx];
	}
	// 평균과 합계 출력 
	printf("합계 : %d, 평균 : %.2f\n", sum, (float)sum / LEN);

	printArray(score, LEN);

	sum = getSum(score, LEN);

	return 0;
}

