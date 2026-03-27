/************************************************************************
* Filename : ex02_array.c
* Description : 반복문 - while
*				반복코드 수행 후에 조건 검사진행
*				반드시 코드 수행이 1회 진행됨!!
*
* History : 2026.01.02 BY SHK
* Note
**************************************************************************/

#include <stdio.h>			// C언어 표준입출력 라이브러리

//--------------------------------------------------------
// 배열 초기화 방법들 
//--------------------------------------------------------

int main(void)
{
	//  지역변수 선언 및 초기화
	//int score1, score2, score3, ..., score 30;
	int score[5] = { 90,80,50,80,100 };
	short nums[] = { 11, 22, 33, 44, 55, 66, 77, 88, 99, 0, 9, 8, 7, 6, 5, 4, 32, 12, 32 };


	// 배열의 요소 개수 및 배열 전체 사용 메모리 크기 출력 
	int cnt = 0, totalBytes = 0;

	cnt = sizeof(score) / sizeof(score[0]);
	totalBytes = cnt * sizeof(score[0]);

	printf(" score 배열의 요소 : %d개, 총 사용 메모리 : %dbytes, %llubytes\n", cnt, totalBytes, sizeof(score));

	cnt = sizeof(nums) / sizeof(nums[0]);
	totalBytes = cnt * sizeof(nums[0]);

	printf(" score 배열의 요소 : %d개, 총 사용 메모리 : %dbytes,%llubytes\n", cnt, totalBytes, sizeof(nums));
	return 0;
}

