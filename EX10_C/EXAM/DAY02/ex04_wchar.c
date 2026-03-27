/************************************************************************
* Filename : ex03_char.c
* Description : 확장문자형 타입
*				아스키코드 제외한 기업/국가에서 추가한 문자
*				Windows는 2바이트에 저장 / 
*				limits.h에서 문자형 타입의 최소/최대값 선언
*				아스키코드표 기반 변환 진행
* History : 2025.12.29 BY SHK
* Note
**************************************************************************/
// 라이브러리 로딩
#include <stdio.h> //입출력 함수들
#include <wchar.h>
#include <locale.h>
//#include <string.h>

// 엔트리 포인트 함수 : OS에서 실행 시 호출하는 함수

int main(void)
{
	wchar_t wch = L'가';
	setlocale(LC_ALL, "");
	const char* loc = setlocale(LC_ALL, "");
	printf("setlocale = %s\n", loc ? loc : "(null");

	//printf("wchar => %lc\n", wch); // 확장 문자형 출력 X
	wprintf(L"wchar => %lc\n", wch);
	                 
	return 0;
}