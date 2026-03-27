/************************************************************************
* Filename : ex07_if_elseif_else.c
* Description : 다중 조건문
*				조건부 연산자 즉, 삼항연산자 비교 
* History : 2025.12.31 BY SHK
* Note
**************************************************************************/

#include <stdio.h>

//====================
// 엔트리포인트 함수 
//====================
int main(void) {

	int a = 0;
	int num = 0;
	char ch = 0;

	printf("짝수 & 홀수 그리고 문자 1개를 입력하시오 :");
	scanf("%d %c", &a, &ch);
	//if (a % 2 == 0)
	//{
	//	printf("짝수입니다 %d\n", a);
	//}
	//else printf("홀수입니다 %d\n", a);
	//if (b % 2 == 0)
	//{
	//	printf("짝수입니다 %d\n", b);
	//}
	//else printf("홀수입니다 %d\n", b);

	//-> 조건부 연산자 즉 , 삼항연산자로 구현 
	num = (a % 2 == 0) ? printf("짝수입니다\n") : printf("홀수입니다\n");
		//if ('a' <= ch <= 'z' || 'A' <= ch <= 'Z')
		//{
		//	printf("문자입니다 %c\n", ch);
		//}
		//if (ch >= 'A' && ch <= 'Z')
		//	printf("%c - 대문자", ch);
		//else if (ch >= 'a' && ch <= 'z')
		//	printf("%c - 소문자", ch);
		//else
		//	printf("%c - 알파벳 아닙니다!", ch);

		//-> 조건부 연산자 즉 , 삼항연산자로 구현 
		(ch >= 'A' && ch <= 'Z') ? printf("%c - 대문자", ch) : ((ch >= 'a' && ch <= 'z') ? printf("%c - 소문자", ch) : printf("%c - 알파벳 아닙니다!", ch));
	return 0;

}	// 지역변수 선언 및 초기화
//int result = 0, n1 = 0, n2 = 0;
//int score = 85;
//char grade = 0;

// 학점 출력하기 =>  90이상 A, 80이상 B, 나머지는 C
//grade = (score >= 90) ? 'A' : ((score >= 80) ? 'B' : 'C');
//printf("score=%c\n", grade);
//// 2개 정수 입력 받기
//printf("2개 정수 입력(예 : 10 20:");
//scanf("%d %d", &n1, &n2);
//
//
//// 연산결과 출력 
//result = (n1 == n2) ? n1 * n2 : n1 / n2;
//
//printf("n1=%d, n2=%d, result=%d\n", n1, n2, result);