/************************************************************************
* Filename : ex03_2d_array
* Description : 2차원 배열 선언 및 초기화
* History : 2026.01.05 BY SHK
* Note
**************************************************************************/

#include <stdio.h>			// C언어 표준입출력 라이브러리

//--------------------------------------------------------
// 변수와 배열 차이 이해 
//--------------------------------------------------------

// -------------------------------------------------------
// Entry Point [실습] 2차원 배열 선언 및 초기화
//					  행과 열 개수 계산
//					  5명 학생의 3과목 점수 저장 
// -------------------------------------------------------

int main(void)
{
	// 변수 선언 + 초기화
	int jumsu[5][3] = { 0 };

	const int ROWS = sizeof(jumsu) / sizeof(jumsu[0]);
	const int COLS = sizeof(jumsu[0]) / sizeof(jumsu[0][0]);
	printf(" 전체 배열의 크기 : %lluBytes\n", (unsigned long long)sizeof(jumsu)); // sizeof(배열명)
	printf(" 행 크기 : %zuBytes\n", sizeof(jumsu[0])); // sizeof(배열명[0])
	printf(" 요소 크기 : %zuBytes\n", sizeof(jumsu[0][0])); // sizeof(배열명[0][0])

	// 점수 입력 받기 => 행 단위 즉, 한 번에 3개과목 점수 입력 받기 
	int c = 0;
	int total = 0;
	int avg = 0;
	for (int r = 0; r < ROWS; r++)
	{
		printf("\n학생의 국,영,수 점수 입력 (예: 90 80 50):",r+1);
		{
			if (scanf("%d %d %d", &jumsu[r][c], &jumsu[r][c + 1], &jumsu[r][c + 2]) != 3) return 0;
			//for (int i = 0; i < ROWS; i++)
				//printf("합계 = %d, 평균 = %d\n ", jumsu[r + i][c] + jumsu[r + i][c + 1] + jumsu[r + i][c + 2], (jumsu[r + i][c] + jumsu[r + i][c + 1] + jumsu[r + i][c + 2]) / 3);
		}
	}
	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
			total += jumsu[r][c];

		avg = (float)total / COLS;
		printf("%d 번 학생 합계 %d, 평균 %f\n", r + 1, total, avg);
	}
	 
	// 학생 별로 합계, 평균 출력 

	return 0;
}

