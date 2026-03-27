//// 378p 구구단 
//#include "D0106_WORK_이재권.h"
//#include <stdio.h>
//int multiply(int x, int y) {
//	int result = x * y;
//
//	return result;
//}
//
//int getUserInput(void) {
//	int num;
//
//	printf("input a number(2~9):");
//	scanf("%d", &num);
//
//	return num;
//}
//
//void printGugudan(int dan) {
//	int i;
//
//	for (i = 1; i <= 9; i++) {
//		int result = multiply(dan, i);
//		printf("%d*%d=%2d\n", dan, i, result);
//	}
//}
//
//void printGugudanAll(void) {
//	int i, j;
//
//	for (i = 1; i <= 9; i++) {
//		for (j = 2; j <= 9; j++) {
//			printf("%d*%d=%2d ", j, i, multiply(j, i));
//		}
//		printf("\n");
//	}
//}

//412p
#include <stdio.h>
#include "D0106_WORK_이재권.h"

//void sumScore(void) {
//	int i, j;
//
//	// 학생별 총점 계산 (가로 합계)
//	for (i = 0; i < STU; i++) {
//		score[i][SUB] = 0; // 합계 초기화 (안전을 위해 추가)
//		for (j = 0; j < SUB; j++) {
//			score[i][SUB] += score[i][j];
//		}
//	}
//
//	// 과목별 총점 계산 (세로 합계) - 맨 밑줄 출력을 위해 추가
//	for (j = 0; j < SUB; j++) {
//		score[STU][j] = 0;
//		for (i = 0; i < STU; i++) {
//			score[STU][j] += score[i][j];
//		}
//	}
//}
//
//void printScore(void) {
//	int i, j;
//	printf("번호 국어 영어 수학 총점  평균\n");
//	printf("========================================\n");
//
//	for (i = 0; i < STU; i++) {
//		printf("%d   ", i + 1);
//
//		// [수정] j < STU 가 아니라 j < SUB (과목수)여야 합니다.
//		for (j = 0; j < SUB; j++) {
//			printf("%3d  ", score[i][j]);
//		}
//
//		printf(" %3d  %5.1f\n", score[i][SUB], score[i][SUB] / (float)SUB);
//	}
//	printf("========================================\n총점");
//
//	for (j = 0; j < SUB; j++)
//		printf("%3d  ", score[STU][j]);
//	puts("");
//}
#include <stdio.h>

extern int gv;           

void   gfunc(void);     
static void sfunc(void); 

static void sfunc(void) {
	printf("sfunc() - sub4.c\n");
	gv = 200;
}

void gfunc(void) {        
	sfunc();
	printf("gfunc(%d)\n", gv);
}