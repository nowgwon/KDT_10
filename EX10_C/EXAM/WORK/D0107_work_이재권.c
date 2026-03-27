/*===========================================
* FILE NAME : D0107_work_이재권.c
* DESCRIPTION : 교재 7장  p. 428 ~ 487
* Author : JK
* DATE : 2026-01-10
===========================================*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 7장 예제 함수 원형 선언 -------------
void quiz7_1();
void example7_1();
void example7_2();
void quiz7_2();
void example7_3();
void example7_4();
void example7_5();
void example7_6();
void example7_7();
void example7_9();
void example7_10();
void example7_11();
void example7_12();
void quiz7_3();
void example7_13();
void example7_14();
void example7_15();
void quiz7_4();
void quiz7_5();
void example7_16();
void example7_19();


// 메인 함수 ---------------------------
int main(void) {
	quiz7_1();
	example7_1();
	example7_2();
	quiz7_2();
	example7_3();
	example7_4();
	example7_5();
	example7_6();
	example7_9();
	example7_10();
	example7_11();
	example7_12();
	quiz7_3();
	example7_13();
	example7_14();
	example7_15();
	quiz7_4();
	quiz7_5();
	example7_16();
	example7_19();

	return 0;
}

// 예제 및 퀴즈 ========================

// 퀴즈 7-1 ----------------------------
void quiz7_1() {
	printf("64 bit OS에서 가능한 메모리 주소의 범위는?\n");
	printf("2^64-1 ");
}
// --------------------------------------

// 예제 7-1 -----------------------------
void example7_1() {
	int i = 5;
	int* p = &i;

	printf("i = %d\n", i);   // 변수 i 에 저장된 값을 출력 
	printf("&i = %p\n", &i); // 변수 i의 주소를 출력
	printf("p = %p\n", p);	 // 포인터 p에 저장된 값을 출력
	printf("&p=%p\n", &p);   // 포인터 p의 주소를 출력

}

// 예제 7-2 -----------------------------
void example7_2() {
	int i = 200;
	int* ptr = &i;

	*ptr = *ptr + 1;	// i = i + 1;

	printf("i    = %d\n", i);   // 변수 i 에 저장된 값을 출력 
	printf("*ptr = %d\n", *ptr); // 변수 i의 주소를 출력
	printf("&i   = %p\n", &i);	 // 포인터 p에 저장된 값을 출력
	printf("ptr  = %p\n", ptr);   // 포인터 p의 주소를 출력

}

// 퀴즈 7-2 ----------------------------
void quiz7_2() {
	int i = 100;
	int* ptr = &i;
	int i2 = *ptr;

	*ptr = 200;

	printf("i = %d\n", i);				// 100
	printf("i2 = %d\n", i2);			// 200
	printf("*ptr = %d\n", *ptr);		// i의 주소 
	printf("&i = %p\n", &i);			// i의 주소
	printf("ptr = %p\n", ptr);		    // i의 주소 

}

// 예제 7-3 ----------------------------
void example7_3() {
	int i = 200;
	int* ptr = &i;
	
	printf("i =%d\n", i);			// 200
	printf("&i = %p\n", &i);		// i주소
	printf("*&i = %d\n", *&i);		// 200
	puts("");
	printf("ptr = %p\n", ptr);		// i주소
	printf(" *ptr = %d\n", *ptr);	//	200
	printf("&*ptr = %p\n", &*ptr);  // i주소
}


// 예제 7-4 ----------------------------
void example7_4() {
	char   ch;
	int		i;
	float	f;
	double	d;

	char*	pch = &ch;
	int*	 pi = &i;
	float*	 pf = &f;
	double*  pd = &d;

	printf("sizeof(pch) = %d\n", sizeof(pch)); // 8
	printf("sizeof(pi) = %d\n", sizeof(pi));   // 8
	printf("sizeof(pf) = %d\n", sizeof(pf));   // 8
	printf("sizeof(pd) = %d\n", sizeof(pd));   // 8
	puts("");
	printf("sizeof(*pch) = %d\n", sizeof(*pch)); // 1
	printf("sizeof(*pi) = %d\n", sizeof(*pi));	 // 4
	printf("sizeof(*pf) = %d\n", sizeof(*pf));   // 4 
	printf("sizeof(*pd) = %d\n", sizeof(*pd));   // 8
}

// 예제 7-5 ----------------------------
void example7_5() {
	int i = 0x1B2B3B4B;
	int* pi = &i;
	char* pc = (char*)pi;		
	short* ps = (short*)pi;

	printf("&i=%p\n", &i); // 
	printf("pi=%p\n", pi);
	printf("pc=%p\n", pc);
	printf("ps=%p\n", ps);  // 위 부터 밑까지 같은 주소 값이 나온다.

	printf("*pi=%X\n", *pi);	// 여기서부터 리틀 앤디언이 적용되어 4B
	printf("*pc=%X\n", *pc);    // 4B
	printf("*ps=%X\n", *ps);    // 3B4B
	printf("*(int*)pc = %X\n", *(int*)pc); // 0x1B2B3B4B

}

// 예제 7-6 ----------------------------
void example7_6() {

	float f = 12.625f;
	float* pf = &f;
	unsigned* pu = (unsigned*)pf;

	printf("f=%f\n", f);
	printf("pf=%p\n", pf);	// 주소 같음
	printf("pu=%p\n", pu);	// 주소 같음
	printf("*pf=%f\n", *pf); // 예상한 값
	printf("*pu=%X\n", *pu); // 소수까지 비트로 봐서 그걸 10진수로 변환하니 매우 큰 값이 나온다.

}

// 예제 7-７ ---------------------------

void example7_7() {

	int i = 0x1B2B3B4B; //
	int* pi = &i;
	unsigned addr = (unsigned)pi;

	printf("i =%X\n", i);
	printf("&i =%p\n", &i);
	printf("pi =%p\n", pi);
	printf("*pi =%X\n", *pi);

}

// 예제 7-9 ----------------------------
void example7_9() {
	const int MAX = 999;
	int i = 100;

	const int* pci;		// 상수 포인터 선언 - 포인터가 가르키는 대상이 상수다.
	int* ptr;

	const int* const PCI = &MAX;	// 상수 포인터 상수 PCI 선언 대상과 포인터 모두 상수 ???이 게 뭐야
		  int* const PTR = &i;					 // 포인터 상수 ptr선언 포인터가 상수 

	printf("MAX = %d\n", MAX);
	printf("i = %d\n", i);


	pci = &MAX;
	ptr = (int*)&MAX;	

	*ptr = 666;        


	pci = &i;
	ptr = &i;

	*ptr = 200;
	printf("MAX = %d\n", MAX);
	printf("i = %d\n", i);

	
	*PTR = 300;		
	printf("MAX = %d\n", MAX);
	printf("i=%d\n", i);
}// 결론 포인터 상수가 가르키는 상수만 변경 가능 
// -------------------------------------
        
// 예제 7-10 ---------------------------
void example7_10() {
	int arr[4] = { 0,1,2,3 };
	int* ptr = &arr[0];

	printf("*ptr  =%d, ptr    =%p\n", *ptr, ptr);
	printf("arr[0]=%d, &arr[0]=%p\n", arr[0], &arr[0]);
	printf("arr[1]=%d, &arr[1]=%p\n", arr[1], &arr[1]);
	printf("arr[2]=%d, &arr[2]=%p\n", arr[2], &arr[2]);
	printf("arr[3]=%d, &arr[3]=%p\n", arr[3], &arr[3]);

	return 0;
}
// 예제 7-11 ---------------------------
void example7_11() {

	char* pc = (char*)0x100;
	short* ps = (short*)0x100;
	int* pi = (int*)0x100;

	printf("sizeof(char) = %d\n", sizeof(char));
	printf("sizeof(short) = %d\n", sizeof(short));
	printf("sizeof(int) = %d\n", sizeof(int));

	for (int i = 0; i < 6; i++) {
		printf("pc++ = 0x%x\tps++ = 0x%x\tpi++ = 0x%x\n", pc++, ps++, pi++);
	}
}


// 예제 7-12 ---------------------------
void example7_12() {

	int arr[] = { 0,1,2,3,4 };
	int* ptr = &arr[0];
	const int LEN = sizeof(arr) / sizeof(arr[0]);
	int i;

	
	for (i = 0; i < LEN; i++)
		printf("ptr++=%p, &arr[%d]=%p\n", ptr++, i, &arr[i]);
	puts("");	

	ptr = &arr[0]; 

	
	for (i = 0; i < LEN; i++)
		printf("*ptr++ = %d, arr[%d]=%d\n", *ptr++, i, arr[i]);

}
// -------------------------------------

// 퀴즈 3 ----------------------------
void quiz7_3() {
	int arr[] = { 1,2,3,4,5,6 };
	int* ptr = &arr[0];

	int sum = 0;
	float avg = 0.0f;

	const int LEN = sizeof(arr) / sizeof(arr[0]);
	for (int i = 0; i < LEN; i++)
		sum += *ptr++;


	avg = (float)sum / LEN;

	printf("sum = %d\n", sum);
	printf("avg = %f\n", avg);

}
// -------------------------------------

// 예제 7-13 ---------------------------
void example7_13() {
	int arr[4];
	int* ptr = (int*)0x110;
	intptr_t diff;

	printf("ptr-3 = %p\n", ptr - 3);
	printf("ptr-2 = %p\n", ptr - 2);
	printf("ptr-1 = %p\n", ptr - 1);
	printf("ptr+0 = %p\n", ptr);
	printf("ptr+1 = %p\n", ptr + 1);
	printf("ptr+2 = %p\n", ptr + 2);
	printf("ptr+3 = %p\n", ptr + 3);
	printf("(char*)ptr+3 = %p\n", (char*)ptr + 3);
	printf("(unsigned)ptr+3=%x\n", (unsigned)ptr + 3);

	diff = (char*)&arr[0] - (char*)&arr[2];
	printf("(char*)&arr[0] - (char*)&arr[2] = %d\n", diff);

}
// -------------------------------------

// 예제 7-14 ---------------------------
void example7_14() {

	int arr[4] = { 0,1,2,3 };
	int* ptr = &arr[0];
	int* ptr2;
	int sum = 0;

	ptr2 = ptr;		
	printf("ptr = %p\n", ptr);
	printf("ptr2 = %p\n", ptr2);

	if (ptr == ptr2) {
		printf("ptr과 ptr2가 같은 대상을 가리킴. \n");
	}
	else {
		printf("ptr과 ptr2가 다른 대상을 가리킴. \n");
	}

	while (ptr <= &arr[3]) {
		printf("*ptr++ = %d\n", *ptr++);
	}

	while (ptr2 <= &arr[3]) {
		sum += *ptr2++;
	}

	printf("sum = %d\n", sum);

}

void example7_15() {

	int arr[4] = { 0,1,2,3 };
	int* ptr = &arr[0];

	printf("arr = %p \t ptr = %p\n", arr, ptr);
	printf("arr+1 = %p \t ptr+1 = %p\n", arr + 1, ptr + 1);
	printf("arr+2 = %p \t ptr+2 = %p\n", arr + 2, ptr + 2);
	printf("arr+3 = %p \t ptr+3 = %p\n", arr + 3, ptr + 3);

	printf("*arr = %d \t *ptr = %d\n", *arr, *ptr);
	printf("*(arr+1) = %d \t *(ptr+1) = %d\n", *(arr + 1), *(ptr + 1));
	printf("*(arr+2) = %d \t *(ptr+2) = %d\n", *(arr + 2), *(ptr + 2));
	printf("*(arr+3) = %d \t *(ptr+3) = %d\n", *(arr + 3), *(ptr + 3));

	printf("arr[0] = %d \t ptr[0] = %d\n", arr[0], ptr[0]);
	printf("arr[1] = %d \t ptr[1] = %d\n", arr[1], ptr[1]);
	printf("arr[2] = %d \t ptr[2] = %d\n", arr[2], ptr[2]);
	printf("arr[3] = %d \t ptr[3] = %d\n", arr[3], ptr[3]);

}
// -------------------------------------

// 퀴즈 4 ----------------------------
void quiz7_4() {

	printf("다음 문장 중 에러가 발생하지 않는 것?\n");
	printf("int arr[1] = {100};\n");
	printf("int *ptr = &arr[0];\n");
	printf("int i =1, sum=0;\n");

	printf("1) arr++;\n");
	printf("2) ptr = arr + 1;\n");
	printf("3) arr = arr + 1;\n");
	printf("4) sum += *(arr+i);\n");
	printf("5) sum += *arr++;\n");
	printf("6) sum += (*arr)++;\n");

	// 정답 : 2, 4, 6
}
// -------------------------------------

// 퀴즈 7-5 ----------------------------
void quiz7_5() {

	printf("sizeof(arr)은 배열의 크기 // 정수형 4개이므로 4 x 4 = 16바이트\n");
	printf("sizeof(arr+0)은 포인터의 크기 //. arr+0은 배열의 첫 원소 주소다.\n 64비트 OS이므로 8바이트\n");
}
// -------------------------------------

// 예제 7-16 ----------------------------
void example7_16() {
	 
	int arr[4] = { 0,1,2,3 };
	int* ptr = arr;

	printf("arr = %p\n", arr);
	printf("ptr = %p\n", ptr);
	printf("arr == ptr ?  %d\n", arr == ptr);
	printf("arr != ptr ?  %d\n", arr != ptr);
	printf("arr + 1 < ptr  ? %d\n", arr + 1 < ptr);
	printf("sizeof(arr) = %d\n", sizeof(arr));
	printf("sizeof(arr+1) = %d\n", sizeof(arr + 1));
	printf("sizeof(ptr) = %d\n", sizeof(ptr));
	printf("sizeof(arr-ptr) = %d\n", sizeof(arr - ptr));
}

// 예제 7-19 ----------------------------
void example7_19() {
	int arr[1][1] = { 100 };

	printf("arr       =%p\n", arr);
	printf("arr[0]    =%p\n", arr[0]);
	printf("&arr[0][0]=%p\n", &arr[0][0]);
	printf("arr[0][0] =%d\n", arr[0][0]);
	printf("*arr      =%p\n", *arr);
	printf("*(int*)arr=%d\n", *(int*)arr);
	printf("**arr     =%d\n", **arr);

	return 0;
}