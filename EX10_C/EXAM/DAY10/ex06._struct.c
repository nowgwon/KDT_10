/*===========================================
* FILE NAME : ex06_struct.c
* DESCRIPTION : 구조체 포인터
* Author : JK
* DATE : 2026-01-12
===========================================*/

#include <stdio.h>
#include <string.h>

// =======================================
// USER Define TYPE
// =======================================
// 날짜 타입

struct student {
	int no;
	int kor, math, eng;

};

// - 타입 재정의
typedef struct student Student;

// -------------------------------------
// Entry Point Function
// ------------------------------

int main(void)
{
	// 변수 선언 및 초기화
	Student st1 = { 1,100,100,100 };
	Student* pst = &st1;

	Student st2 = st1;				// *&st1;

	printf("[st1] %d, %d, %d, %d\n", st1.no, st1.kor, st1.eng, st1.math);
	printf("[st2] %d, %d, %d, %d\n", st2.no, st2.kor, st2.eng, st2.math);
	printf("[pst->] %d, %d, %d, %d\n", pst->no, pst->kor, pst->eng, pst->math);

	// 역참조연산자로 멤버 접근
	(*pst).kor = 90;
	pst->kor   = 89;

	return 0;
}
