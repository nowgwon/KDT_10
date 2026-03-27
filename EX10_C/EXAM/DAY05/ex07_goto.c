/************************************************************************
* Filename : ex07_goto.c
* Description : 반복문 - while
*				반복코드 수행 후에 조건 검사진행
*				반드시 코드 수행이 1회 진행됨!!
*
* History : 2026.01.02 BY SHK
* Note
**************************************************************************/

#include <stdio.h>			// C언어 표준입출력 라이브러리
#include <stdlib.h>			// C언어 표준라이브러리
#include <time.h>			// C언어 시간관련 라이브러리

int main(void)
{
START:
	printf("시작\n");

	goto JUMP;
	
	printf("이 문장은 실행되지 않습니다.\n");

JUMP:
	printf("JUMP 라벨로 이동했습니다.\n");

	goto START;

	return 0;
}