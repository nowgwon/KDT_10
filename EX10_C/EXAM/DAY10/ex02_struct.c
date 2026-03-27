/*===========================================
* FILE NAME : ex02_struct.c
* DESCRIPTION :
* Author : JK
* DATE : 2026-01-12
===========================================*/

#include <stdio.h>
#include <string.h>

// =======================================
// USER Define TYPE
// =======================================
// 날짜 타입

struct date {
	int year;
	int month;
	int day;
};

struct userScore {
	char userid[8];
	struct date inputDate;
	struct date changeDate;

};

// - 타입 재정의
typedef struct userScore UserScore;

// -------------------------------------
// Entry Point Function
// ------------------------------

int main(void) 
{
	// 변수 선언 및 초기화
	UserScore s1 = { "s1", {2026, 1, 1}, {2026, 2, 1} };
	UserScore s2 = s1;

	// 사용자 정보 확인 출력 
	printf("[s1] id:%s, in : %d - %d - %d, change : %d - %d - %d\n",
		s1.userid, 
		s1.inputDate.year, s1.inputDate.month, s1.inputDate.day,
		s1.changeDate.year, s1.changeDate.month, s1.changeDate.day);
	
	// 사용자 정보 변경
	strcpy(s1.userid, "newID");
	s1.inputDate.year = 2025;
	s1.changeDate.year = 2025;
	s1.changeDate.month = 3;
	s1.changeDate.day = 13;

	printf("[s1] id:%s, in : %d - %d - %d, change : %d - %d - %d\n",
		s1.userid,
		s1.inputDate.year, s1.inputDate.month, s1.inputDate.day,
		s1.changeDate.year, s1.changeDate.month, s1.changeDate.day);

	return 0;
}
