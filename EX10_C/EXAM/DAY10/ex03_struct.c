/*===========================================
* FILE NAME : ex03_struct.c
* DESCRIPTION : 회원정보 저장 및 확인
* Author : JK
* DATE : 2026-01-12
===========================================*/

#include <stdio.h>
#include <string.h>

// =======================================
// USER Define TYPE
// =======================================
// - 회원 타입 구조체
// - 아이디
// - 비번
// - 이름
// - 나이 
// - 날짜 타입 구조체
// - 년
// - 월
// - 일
// =======================================
// 날짜 타입

struct date {
	int year;
	int month;
	int day;
};

struct userData {
	char password[6];
	char name[6];
	int age;
};

struct userScore {
	char userid[8];
	struct userData inputDate;
	struct userData changeDate;
	struct date inputDate;
	struct date changeDate;
};

// - 타입 재정의
typedef struct userScore UserScore;

// -------------------------------------
// Entry Point Function
//  - 회원은 2명 
//   * 1번째 회원은 생성과 동시에 초기화
//   * 2번째 회원은 입력 받은 정보로 저장 
// ------------------------------

int main(void)
{
	// 변수 선언 및 초기화
			//       id password name age inputDate (year, month, day)
	UserScore s1 = { "nowgwon",{2026, 1, 1}, {2026, 2, 1}, { 2026, 1, 1 }, {2026, 2, 1} };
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
