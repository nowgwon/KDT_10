//#include <stdio.h>
//#include <time.h>
//#include <stdlib.h>
//#include <string.h>
//
//#define LEN 11



//int main(void){
//	int bingo[SIZE][SIZE];
//	int i, j, x, y, tmp, num;
//
//	for (i = 0; i < SIZE * SIZE; i++) {
//		bingo[i/SIZE][i%SIZE] = i + 1;
//	}
//	srand(time(NULL));
//
//	for (i = 0; i < SIZE* SIZE * 2; i++)
//	{
//		x = rand() % SIZE;
//		y = rand() % SIZE;
//		
//		tmp = bingo[0][0];
//		bingo[0][0] = bingo[x][y];
//		bingo[x][y] = tmp;
//	}
//	do {
//		for (i = 0; i < SIZE; i++) {
//			for (j = 0; j < SIZE; j++)
//				printf("%2d ", bingo[i][j]);
//			puts("");
//		}
//		puts("");
//			
//		printf("1~%d의 숫자를 입력하시오. 종료는 0번", SIZE * SIZE);
//		scanf("%d", &num);
//
//		for(i= 0; i < SIZE * SIZE; i++) {
//			if (bingo[i / SIZE][i % SIZE] == num) {
//				bingo[i / SIZE][i % SIZE] = 0;
//				break;
//
//			}
//		}
//	} while (num != 0);
//
//	return 0;
//}
	//char board[SIZE][SIZE] = { 0 };            
	//char shipBoard[SIZE - 1][SIZE - 1] = {
	//	//  1  2  3  4  5  6  7  8  9                                         
	//	  { 0, 0, 0, 0, 0, 0, 1, 0, 0 },                           
	//	  { 1, 1, 1, 1, 0, 0, 1, 0, 0 },                           
	//	  { 0, 0, 0, 0, 0, 0, 1, 0, 0 },                          
	//	  { 0, 0, 0, 0, 0, 0, 1, 0, 0 },                           
	//	  { 0, 0, 0, 0, 0, 0, 0, 0, 0 },                           
	//	  { 1, 1, 0, 1, 0, 0, 0, 0, 0 },                       
	//	  { 0, 0, 0, 1, 0, 0, 0, 0, 0 },                     
	//	  { 0, 0, 0, 1, 0, 0, 0, 0, 0 },                        
	//	  { 0, 0, 0, 0, 0, 1, 1, 1, 0 },                           
	//};

	//int i, j;
	//int x, y;

	//for (i = 1; i < SIZE; i++)
	//{
	//	board[0][i] = board[i][0] = i + '0';
	//}

	//while (1) 
	//{
	//	printf("좌표를 입력하세요. (종료는 0 0)>");
	//	scanf("%d %d", &x, &y);

	//	if (x == 0 || y == 0) {
	//		break;
	//	}
	//	else if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
	//		printf("잘못된 입력입니다. 다시 입력해주세요.\n");
	//		continue;
	//	}
	//	board[x][y] = shipBoard[x - 1][y - 1] ? 'O' : 'X';
	//	for (i = -0; i < SIZE; i++) {
	//		for (j = 0; j < SIZE; j++) {
	//			printf("%c", board[i][j]);
	//		}
	//		puts("");
	//	}
	//	puts("");
	//}
	//return 0;

//int main(void) {
//	int m1[2][3] = {
//		{1,2,3},
//		{4,5,6}
//	};
//	int m2[3][2] = {
//		{1,2},
//		{3,4},
//		{5,6}
//	};
//
//	int m3[sizeof(m1) / sizeof(m1[0])][sizeof(m2[0]) / sizeof(m2[0][0])] = { 0 };
//
//	const int ROW = sizeof(m1) / sizeof(m1[0]);
//	const int COL = sizeof(m2[0]) / sizeof(m2[0][0]);
//	const int M2_ROW = sizeof(m2) / sizeof(m2[0]);
//
//	int i, j, k;
//
//	for (i = 0; i < ROW; i++) {
//		for (j = 0; j < COL; j++) {
//			for (k = 0; k < M2_ROW; k++) {
//				m3[i][j] += m1[i][k] * m2[k][j];
//			}
//		}
//	}
//
//	for (i = 0; i < ROW; i++) {
//		for (j = 0; j < COL; j++)
//			printf("%3d ", m3[i][j]);
//		puts("");
//
//	}
//
//	return 0;
//} 

//int main(void) {
//	char words[][LEN] = {
//		"television", "computer", "mouse","phone"
//	};
//	char question[LEN];
//	char answer[50];
//	
//	int i, j, n, word_len;
//	char tmp;
//	
//	const int WORD_CNT = sizeof(words) / sizeof(words[0]);
//
//	srand((unsigned)time(NULL));
//
//	for (i = 0; i < WORD_CNT; i++) {
//		word_len = strlen(words[i]);
//		strcpy(question, words[i]);
//		
//		for (j = 0; j < word_len; j++) {
//			n = rand() % word_len;
//
//			tmp = question[j];
//			question[j] = question[n];
//			question[n] = tmp;
//		}
//
//		printf("Q%d. %s의 정답을 입력하세요.>", i + 1, question);
//		gets(answer);
//
//		if (strcmp(words[i], answer) == 0)
//			printf("맞았습니다.\n");
//		else
//			printf("틀렸습니다.\n");
//	}
//	return 0;
//}

//#include <stdio.h>                                                                   
//#define STU 4                                                         
//#define SUB 3                                                             
//
//int main(void) {
//	int score[STU + 1][SUB + 1] = {
//		{ 100, 100, 100 },
//		{  25,  20,  20 },
//		{  35,  30,  30 },
//		{  45,  40,  40 }
//	};
//	int i, j;
//
//	printf("번호 국어 영어 수학 총점  평균\n");
//	printf("===============================\n");
//
//	for (i = 0; i < STU; i++) {
//		printf(" %d   ", i + 1);
//
//		for (j = 0; j < SUB; j++) {
//			score[i][SUB] += score[i][j];
//			score[STU][j] += score[i][j];
//			printf("%3d  ", score[i][j]);
//		}
//
//		printf(" %3d  %5.1f\n", score[i][SUB], score[i][SUB] / (float)SUB);
//	}
//	printf("총점 ");
//
//	for (j = 0; j < SUB; j++)
//		printf("%3d  ", score[STU][j]);
//	puts("");
//
//	return 0;
//}

//#include <stdio.h>                                                            
//#include <string.h>                                                           
//
//int main(void) {
//	char words[][2][10] = {
//		{"chair","의자"},       
//		{"computer","컴퓨터"},  
//		{"integer","정수"}            
//	};
//	char answer[20];
//
//	int i, right;
//
//	const int WORD_CNT = sizeof(words) / sizeof(words[0]);
//
//	for (i = 0; i < WORD_CNT; i++) {
//		printf("Q%d. %s의 뜻은?", i + 1, words[i][0]);
//		scanf("%s", answer);
//
//		if (strcmp(words[i][1], answer) == 0) {
//			printf("정답입니다.\n\n");
//			right++;
//		}
//		else {
//			printf("틀렸습니다. 정답은 %s입니다.\n\n", words[i][1]);
//		}
//	}
//	printf("전체 %d 문제중 %d 맞췄습니다.\n",i,right);
//
//	return 0;
//}

// 퀴즈 1

//#include <stdio.h>
//#include <stdlib.h>
//#include <time.h>
//
//int main(void) {
//	int arr[100];
//	const int LEN = sizeof(arr) / sizeof(arr[0]);
//	int i;
//
//	srand((unsigned)time(NULL));
//
//	for (i = 0; i < LEN; i++)
//		arr[i] = rand() % 100 + 1;
//
//	for (i = 0; i < LEN; i++)
//		printf("arr[%d]=%d\n", i, arr[i]);
//
//	return 0;
//}

// 퀴즈 2 
//#include <stdio.h>
//#include <stdlib.h>
//#include <time.h>
//
//int main(void) {
//	int arr1[] = { 1, 2, 3 };
//	int arr2[] = { 4, 5, 6, 7 };
//	int arr3[] = { 8, 9, 10 };
//	int arr[(sizeof(arr1) + sizeof(arr2) + sizeof(arr3)) / sizeof(arr1[0])];
//	int i, pos = 0;
//
//	const int LEN1 = sizeof(arr1) / sizeof(arr1[0]);
//	const int LEN2 = sizeof(arr2) / sizeof(arr2[0]);
//	const int LEN3 = sizeof(arr3) / sizeof(arr3[0]);
//	const int LEN = sizeof(arr) / sizeof(arr[0]);
//
//	for (i = 0; i < LEN1; i++)
//		arr[pos++] = arr1[i];
//
//	for (i = 0; i < LEN2; i++)
//		arr[pos++] = arr2[i];
//
//	for (i = 0; i < LEN3; i++)
//		arr[pos++] = arr3[i];
//
//	return 0;
//}

//퀴즈3

//int main(void) {
//	int arr[] = { 10,20,30,40,50,60,70 };
//	const int LEN = sizeof(arr) / sizeof(arr[0]);
//
//	int i, oddSum = 0, evenSum = 0;
//
//	for (i = 0; i < LEN; i++) {
//		if (i % 2 != 0) {
//			oddSum += arr[i];
//		}
//		else {
//			evenSum += arr[i];
//		}
//	}
//}
// 
// 퀴즈4
//#include <stdio.h>
//#include <stdlib.h>
//#include <time.h>
//
//int main(void) {
//	int ball[9]; 
//	const int LEN = sizeof(ball) / sizeof(ball[0]);
//	int i;
//	int n;
//	int tmp;
//	srand((unsigned)time(NULL));
//
//	for (i = 0; i < LEN; i++)
//		ball[i] = i + 1; 
//	for (i = 0; i < LEN; i++) {
//		n = rand() % LEN;
//		tmp = ball[i];
//		ball[i] = ball[n];
//		ball[n] = tmp;
//	}
//
//	for (i = 0; i < 3; i++)
//		printf("%d", ball[i]);
//	printf("\n");
//
//	return 0;
//}
// 
//퀴즈5
// 
//#include <stdio.h>
//int main(void) {
//	int iArr[] = { 3, 7, 2, 4, 1, 5, 6 };
//	const int LEN = sizeof(iArr) / sizeof(iArr[0]);
//	int i;
//	int j;
//	int tmp;
//	int chk; 
//
//	for (i = 0; i < LEN - 1; i++) {
//		chk = 0; 
//		for (j = 0; j < LEN - 1 - i; j++) {
//			if (iArr[j] < iArr[j + 1]) {
//				tmp = iArr[j];
//				iArr[j] = iArr[j + 1];
//				iArr[j + 1] = tmp;
//
//				chk = 1; 
//			}
//		} 
//
//		if (chk == 0) break; 
//	} 
//
//	for (i = 0; i < LEN; i++)
//		printf("%d", iArr[i]); 
//	printf("\n");
//
//	return 0;
//}
//퀴즈 6
//#include <stdio.h>
//
//int main(void) {
//	char word[200];
//	int i, n;
//	printf("단어를 하나만 입력하세요.");
//	scanf("%s", word);
//	printf("입력한 단어:%s\n", word);
//
//	for (i = 0; word[i] != '\0'; i++);   
//
//	printf("입력한 단어의 문자개수:%d\n", i);
//
//	return 0;
//}

// 퀴즈 7번 다르다 
// 왜냐하면 arr1의 경우 {1,2}끝나면 0 {3,4} 끝나면 0 이렇게 채워지는데
// 밑에는 그냥 1,2,3,4,5,6 채워진 다음 0으로 도배된다
//#include <stdio.h>
//
//int main(void) {
//	int arr[3][3] = { {1,2},{3,4},{5,6} }; 
//	int arr2[3][3] = { 1, 2, 3, 4, 5, 6 }; 
//	int i, j;
//
//	for (i = 0; i < 3; i++)
//		for (j = 0; j < 3; j++)
//			printf("arr[%d][%d]=%d\tarr2[%d][%d]=%d\n", i, j, arr[i][j],
//				i, j, arr2[i][j]);
//
//	printf("\n");
//
//	return 0;
//}

// 퀴즈 8
// #include <stdio.h>

//#define ROW 4
//#define COL 3
//
//int main(void) {
//	int score[ROW][COL] = {
//		{ 100, 100, 100 },
//		{ 20, 20, 20 },
//		{ 30, 30, 30 },
//		{ 40, 40, 40 }
//	};
//
//	int i, j, sum;
//
//	for (i = 0; i < ROW; i++) {
//		sum = 0;    
//		for (j = 0; j < COL; j++) {
//			printf("%3d ", score[i][j]);
//			sum += score[i][j];
//		}
//		printf("sum=%d\n", sum);
//	}
//
//	return 0;
//}

// 퀴즈 9

//#include <stdio.h>
//
//int main(void) {
//	int i, j;
//
//	for (i = 0; i < 3; i++)
//		for (j = 0; j < 3; j++)
//			printf("%d\t%d\t%d\n", i, j, i * 3 + j);
//
//	return 0;
//}

//// 퀴즈 10
//int score[3][8][30][10]; // 3개 학년 , 학급 , 명 , 과목


// 퀴즈 11
//#include <stdio.h>
//
//int main(void) {
//	int score[2][4][3] = {
//		{ 
//			{ 100, 100, 100 }, 
//			{ 90, 90, 90 },    
//			{ 80, 80, 80 },   
//			{ 70, 70, 70 },    
//		},
//		{
//			{ 95, 95, 90 },    
//			{ 85, 85, 80 },    
//			{ 75, 75, 70 },    
//			{ 65, 65, 60 },    
//		}
//	};
//
//	int i, j, k, sum;
//
//	
//	const int BAN = sizeof(score) / sizeof(score[0]);         
//	const int BUN = sizeof(score[0]) / sizeof(score[0][0]);    
//	const int SUB = sizeof(score[0][0]) / sizeof(score[0][0][0]);
//
//	for (i = 0; i < BAN; i++) {
//		printf("[%d반]\n", i + 1);
//
//		for (j = 0; j < BUN; j++) {
//			printf("%d번 ", j + 1);
//			sum = 0; 
//
//			for (k = 0; k < SUB; k++) {
//				printf("%3d ", score[i][j][k]);
//				sum += score[i][j][k];
//			}
//			printf(" sum=%d", sum); 
//			puts("");
//		}
//		puts("");
//	}
//
//	return 0;
//}

// 퀴즈 12

//#include <stdio.h>
//
//int main(void) {
//	int score[][3] = {
//		{ 100, 100, 100 },
//		{ 25, 20, 20 },
//		{ 35, 30, 30 },
//		{ 45, 40, 40 }
//	};
//
//	const int ROW = sizeof(score) / sizeof(score[0]);
//	const int COL = sizeof(score[0]) / sizeof(score[0][0]);
//
//	int koreanTotal = 0, englishTotal = 0, mathTotal = 0;
//	int totalSum = 0; 
//	int sum, i, j;
//
//	printf("번호 국어 영어 수학 총점  평균\n");
//	for (i = 0; i < ROW; i++) {
//		sum = 0;
//
//		
//		koreanTotal += score[i][0];
//		englishTotal += score[i][1];
//		mathTotal += score[i][2];
//
//		printf(" %d  ", i + 1);
//
//		for (j = 0; j < COL; j++) {
//			sum += score[i][j];     
//			totalSum += score[i][j]; 
//			printf("%3d ", score[i][j]);
//		}
//	
//		printf("%3d %5.1f\n", sum, sum / (float)COL);
//	}
//
//	printf("총점 %3d  %3d  %3d  %3d  %5.1f\n", koreanTotal, englishTotal,
//		mathTotal, totalSum, totalSum / (float)(ROW * COL));
//
//	return 0;
//}

//퀴즈 13
//
//#include <stdio.h> 
//#define STU 4 
//#define SUB 3
//
//int main(void) {
//    int score[][STU + 1][SUB + 1] = {
//        {
//            { 100, 100, 100 }, 
//            { 90, 90, 90 },    
//            { 80, 80, 80 },    
//            { 70, 70, 70 }     
//        },
//        { 
//            { 95, 95, 90 },    
//            { 85, 85, 80 },   
//            { 75, 75, 70 },    
//            { 65, 65, 60 }    
//        }
//    };
//
//    const int BAN = sizeof(score) / sizeof(score[0]);
//    int i, j, k;
//
//    for (i = 0; i < BAN; i++) {
//        printf("[%d반]\n", i + 1);
//        printf("번호 국어 영어 수학 총점 평균\n");
//
//
//        for (j = 0; j < STU; j++) {
//            printf("%d ", j + 1);
//
//            for (k = 0; k < SUB; k++) {
//                score[i][j][SUB] += score[i][j][k];   
//                score[i][STU][k] += score[i][j][k];  
//                score[i][STU][SUB] += score[i][j][k]; 
//
//                printf("%3d ", score[i][j][k]);
//            }
//   
//            printf("%4d %5.1f\n",
//                score[i][j][SUB], score[i][j][SUB] / (float)SUB);
//        }
//        printf("총점 ");
//
//  
//        for (k = 0; k <= SUB; k++) {
//            printf("%3d ", score[i][STU][k]);
//        }
//
//        
//        printf("%5.1f ", (float)score[i][STU][SUB] / (STU * SUB));
//
//        printf("\n\n");
//    }
//
//    return 0;
//}

//퀴즈 14

//#include <stdio.h>
//#include <string.h>
//int main(void) {
//	char words[][2][10] = {
//		{ "chair", "의자" },     
//		{ "computer", "컴퓨터" }, 
//		{ "integer", "정수" }     
//	};
//
//	char answer[20];
//	int i, rightAnswer = 0;  
//
//	const int WORD_CNT = sizeof(words) / sizeof(words[0]);
//
//	for (i = 0; i < WORD_CNT; i++) {
//		printf("Q%d. %s의 뜻은?", i + 1, words[i][0]);
//		scanf("%s", answer);
//
//		if (strcmp(words[i][1], answer) == 0) {
//			printf("정답입니다.\n\n");
//			rightAnswer++;  
//		}
//		else {
//			printf("틀렸습니다. 정답은 %s입니다.\n\n", words[i][1]);
//		}
//	}
//
//	printf("전체 %d문제 중 %d문제 맞추셨습니다.\n", i, rightAnswer);
//
//	return 0;
//}