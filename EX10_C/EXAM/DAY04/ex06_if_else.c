/************************************************************************
* Filename : ex06_if_else.c
* Description : 단순 조건문
*				(1) 짝수 & 홀수 출력
*				(2) 문자 1개에 대한 소문자/대문자 출력
* History : 2025.12.31 BY SHK
* Note
**************************************************************************/

#include <stdio.h>

//====================
// 엔트리포인트 함수 
//====================
int main(void) {

	int a = 0;
	int b = 0;
	char ch = 0;

	printf("짝수 & 홀수 그리고 문자 1개를 입력하시오 :");
	scanf("%d %d %c", &a, &b, &ch);
	if (a % 2 == 0) 
	{ printf("짝수입니다 %d\n", a); }
	else printf("홀수입니다 %d\n", a);
	if (b % 2 == 0)
	{
		printf("짝수입니다 %d\n", b);
	}
	else printf("홀수입니다 %d\n", b);

	//if ('a' <= ch <= 'z' || 'A' <= ch <= 'Z')
	//{
	//	printf("문자입니다 %c\n", ch);
	//}
	if (ch >= 'A' && ch <= 'Z')
		printf("%c - 대문자", ch);
	else if (ch >= 'a' && ch <= 'z')
		printf("%c - 소문자", ch);
	else
		printf("%c - 알파벳 아닙니다!", ch);
	return 0;
}