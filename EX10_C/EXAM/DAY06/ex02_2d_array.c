/************************************************************************
* Filename : ex02_2d_array
* Description : 2차원 배열 선언 및 초기화
* History : 2026.01.02 BY SHK
* Note
**************************************************************************/

#include <stdio.h>			// C언어 표준입출력 라이브러리

//--------------------------------------------------------
// 변수와 배열 차이 이해 
//--------------------------------------------------------


int main(void)
{
	//  지역변수 선언 및 초기화
	//int score1, score2, score3, ..., score 30;
	int arr1[2][3] = { {11,22,33}, {44,55,66} };
	int arr2[2][3] = { 11,22,33, 44,55,66 };

	int arr3[2][3] = { {11,22}, {44} };
	int arr4[2][3] = { 11,22,44 };

	// 배열요소 값 확인
	printf("\n\n==> arr1");
	for (int r = 0; r < 2; r++)
	{
		for (int c = 0; c < 3; c++)
			printf("arr[%d]{%d] = %d", r, c, arr1[r][c]);
		printf("\n");
	}
	printf("\n\n==> arr2");
	for (int r = 0; r < 2; r++)
	{
		for (int c = 0; c < 3; c++)
			printf("arr[%d]{%d] = %d", r, c, arr2[r][c]);
		printf("\n");
	}
	printf("\n\n==> arr3");
	for (int r = 0; r < 2; r++)
	{
		for (int c = 0; c < 3; c++)
			printf("arr[%d]{%d] = %d", r, c, arr3[r][c]);
		printf("\n");
	}
	printf("\n\n==> arr4");
	for (int r = 0; r < 2; r++)
	{
		for (int c = 0; c < 3; c++)
			printf("arr[%d]{%d] = %d", r, c, arr4[r][c]);
		printf("\n");
	}
	// 배열이름으로 모든 원소출력 X
	//printf("score => %d\n", score);

	return 0;
}

