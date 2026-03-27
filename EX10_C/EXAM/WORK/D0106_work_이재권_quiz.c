
////6_2
//#include <stdio.h>
//
//
//int add(int x, int y) {
//	int result = x + y;
//	printf("add(%d, %d)이 호출되었습니다.\n", x, y);
//	return result;
//}
//
//int mul(int x, int y) {
//	int result = x * y;
//	printf("mul(%d, %d)이 호출되었습니다.\n", x, y);
//	return result;
//}
//
//int main(void) 
//{
//	printf("main() - add(3,5)=%d, mul(3,5)=%d\n", add(3, 5), mul(3, 5));
//	return 0;
//}


////퀴즈 1
//#include <stdio.h>
//
//int add(int x, int y) {
//	int result = x + y;
//	return result;
//}
//int main(void)
//{
//		printf("%d\n", add(1, add(2, 3)));
//		return 0;
//}


//6_4
//#include <stdio.h>                                                     
//
//int multiply(int x, int y) { return x * y; }
//int abs(int x) { return x > 0 ? x : -x; }
//int diff(int x, int y) { return abs(x - y); }
//int max(int x, int y) { return x > y ? x : y; }
//int min(int x, int y) { return x < y ? x : y; }
//
//int main(void) {
//	int x = 3;
//	int y = 5;
//
//	printf("multiply(%d, %d)=%d\n", x, y, multiply(x, y));
//	printf("abs(%d)=%d\n", -y, abs(-y));
//	printf("diff(%d, %d)=%d\n", x, y, diff(x, y));
//	printf("max(%d, %d)=%d\n", x, y, max(x, y));
//	printf("min(%d, %d)=%d\n", x, y, min(x, y));
//
//	return 0;
//}
// 
// 퀴즈2번
//int max(int x, int y) {
//	return  x > y ? x : y;
//}
//int max3(int x, int y, int z) {
//	return (x > y > z) ? x : (y > z) ? y : z;
//}
// 
// 퀴즈3번 
//int multiply(int x, int y) {
//	int result = x * y;
//	return result;
//} // 메인함수가 없다?
//#include <stdio.h>                                                    
//
//int divide(int x, int y) {
//	if (y == 0) return 0; // 이 문장을 주석처리하면 비정상 종료된다.         
//
//	return x / y;
//}
//
//int main(void) {
//	int x = 4, y = 2;
//
//	printf("%d/%d=%d\n", x, y, divide(x, y));
//
//	y = 0;
//	printf("%d/%d=%d\n", x, y, divide(x, y));
//	return 0;
//}
//퀴즈 4번

#include <stdio.h>

//void printGugudan(int dan) {
//	int i;
//	if (2 > dan || dan > 9) return;
//	for (i = 1; i <= 9; i++)
//		printf("%d*%d=%2d\n", dan, i, dan * i);
//}
//
//int main(void) {
//	printGugudan(10);
//
//	return 0;
//}

//#include <stdio.h>
//
//void second(void) {
//	printf("second()\n");
//}
//void first(void) {
//	second();
//}
//
//int main(void) {
//	first();
//	return 0;
//}

//#include <stdio.h>                                                 
//
//void second(void) {
//	printf("\t\tsecond() - start\n");
//	printf("\t\t\tprintf(\"second()\")\n");
//	printf("\t\tsecond() - end\n");
//}
//
//void first(void) {
//	printf("\tfirst() - start\n");
//	second();
//	printf("\tfirst() - end\n");
//}
//
//int main(void) {
//	printf("main() - start\n");
//	first();
//	printf("main() - end\n");
//
//	return 0;
//}

//#include <stdio.h>                                            
//
//int factorial(int n) {
//	if (n == 1) return 1;  // n의 값이 1이면, 1을 반환한다.           
//
//	return n * factorial(n - 1); // 재귀 호출                     
//}
//
//int main(void) {
//	int result = factorial(5);
//
//	printf("%d!=%d\n", 5, result);
//
//	return 0;
//}

//#include <stdio.h>                                                                   
//
//long long factorial(int n) {
//	if (n <= 0 || n > 20) return -1;  // 매개변수의 유효성 검사.                             
//	if (n <= 1)
//		return 1;
//
//	return n * factorial(n - 1);
//}
//
//int main(void) {
//	int i = 0;
//	int n = 21;
//	long long result = 0;
//
//	for (i = 1; i <= n; i++) {
//		result = factorial(i);
//
//		if (result == -1) {
//			printf("유효하지 않은 값입니다.(0<n<=20):%d\n", n);
//			break;
//		}
//		printf("%2d!=%20lld\n", i, result);
//	}
//
//	return 0;
//}
//#include <stdio.h>
//
//long long power(int x, int n)
//{
//	if (n == 1)
//		return x;
//	return x * power(x, n - 1);
//}
//
//int main(void) {
//	int i, x = 2, n = 5;
//	long long result = 0;
//
//	for (i = 1; i <= n; i++)
//		result += power(x, i);
//
//	printf("result:%d\n", result);
//	return 0;
//
//}
// 
//퀴즈 6
//long long power(int x, int n) {
//    long long result = 1; 
//    int i;
//
//    for (i = 0; i < n; i++) { 
//        result = result * x;  
//    }
//
//    return result;
//}

//#include <stdio.h>                                                       
//
//void func1() {
//	int tmp = 100;
//	int i;
//	for (i = 0; i < 1; i++) {
//		printf("[1]tmp=%d\n", tmp); 
//
//		int tmp = 200;          
//		printf("[2]tmp=%d\n", tmp);         
//	}
//	printf("[3]tmp=%d\n", tmp);    	                  
//}
//int main(void) {
//	func1();
//	return 0;
//}

//#include <stdio.h>                                                                   
//
//int x;                                                 
//
//void func1(void) {
//	int y;                                               
//	x = 1;                                                          
//	y = 2;                                                           
//	//	z = 3;                                
//	//	x2 = 4;                     
//
//	printf("func1() x=%d\n", x);
//	printf("func1() y=%d\n", y);
//	//	printf("func1() z=%d\n", z);                                   
//}
//
//int x2;                                                 
//
//void func2(void) {
//	int z;                                         
//	x = 10;                                                           
//	//	y  = 20;                                      
//	z = 30;                                                                
//	x2 = 40;                               
//
//	printf("func2() x=%d\n", x);
//	//	printf("func2() y=%d\n", y);                           
//	printf("func2() z=%d\n", z);
//	printf("func2() x2=%d\n", x2);
//}
//
//int main(void) {
//	func1();
//	func2();
//	return 0;
//}
//#include <stdio.h>  
//
//int x = 100;
//
//int main(void) {
//	printf("x=%d\n", x);
//
//	int x = 200;
//
//	printf("x=%d\n", x);
//
//	return 0;
//}