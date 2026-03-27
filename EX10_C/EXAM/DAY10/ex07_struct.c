/*===========================================
* FILE NAME : ex07_struct.c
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

// =======================================
// USER Define Function
// =======================================
void printfAttr(Student std) {

	printf(" %d, %d, %d, %d\n", std.no, std.kor, std.eng, std.math);
}

void printfField(const Student *const ptr) {
	// const 하면 값 변경 불가능
	printf(" %d, %d, %d, %d\n", ptr->no, ptr->kor, ptr->eng, ptr->math);
	//Student ss = { 0 };
	// ptr = &ss;
	// 간접적으로 접근해서,, 
	//ptr->math = 77;
	//ptr->kor = 92;
}

// -------------------------------------
// Entry Point Function
// ------------------------------

int main(void)
{
	// 변수 선언 및 초기화
	Student st1 = { 1,100,100,100 };
	Student* pst = &st1;

	Student st2 = st1;				// *&st1;

	// call by VALUE
	printfAttr(st1);
	printf("[st1] %d, %d, %d, %d\n", st1.no, st1.kor, st1.eng, st1.math);

	// call by Reference
	printfField(&st1);
	printf("[st1] %d, %d, %d, %d\n", st1.no, st1.kor, st1.eng, st1.math);



	return 0;
}
