/* *********************************************************************************
* Filename : ex03_input.c
* Description : 표준 입력 함수 중 대표 함수 실습 - scanf()
* Date         : 2025-12-26
* Note         :
* - 문자 1개, 문자 여러개 입력 받고 저장하기 
*********************************************************************************  */

// 라이브러리로딩

//#pragma warning(disable: 4996)
#include <stdio.h>

// 전역변수
int age = 0;
int score = 0;
float height = 0;
// 사용자 정의 함수

// 엔트리포인트 함수 
int main(void) {

	// 입력 데이터 저장용 변수 : 지역변수
	char ch='A';
	char name[10];

	// 변수 주소 출력 : &변수명
	// 주소 저장 타입 point => %p 

	printf(" ch에 저장된 데이터 : %c\n", ch);
	printf(" name에 저장된 데이터 : %p\n", name);

	 // 키보드로 입력 받은 데이터 저장 및 확인
	printf("학점 and 이름 입력 : ");
	scanf("%c, %s", &ch, name);

	scanf("학점 %c, %이름 %s\n", &ch, name);
	return 0;
}
