//// 378p 구구단 
//#include <stdio.h>
//#include "D0106_WORK_이재권.h"
//
//int main(void) {
//	int dan = getUserInput();
//	if (2 <= dan && dan <= 9) {
//		printGugudan(dan);
//	}
//	else {
//		printGugudanAll();
//	}
//	return 0;
//}

//412p
#include <stdio.h>
#include "D0106_WORK_이재권.h"

//int score[STU + 1][SUB + 1] = {
//	{100, 100, 100},
//	{25, 20, 20},
//	{35, 30, 30},
//	{45, 40, 40},
//};
//
//int main(void) {
//	sumScore();
//	printScore();
//	return 0;
//}

#include <stdio.h>                                                             

int gv = 100;  

void   gfunc(void);    
static void sfunc(void);         

extern int main(void) 
{
	gfunc();                            
	sfunc();                                
	return 0;
}

static void sfunc(void) { 

	printf("sfunc() - main4.c\n");
}
