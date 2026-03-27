/*===========================================
* FILE NAME : monster.c
* DESCRIPTION : 몬스터 때려잡기
* Author : JK
* DATE : 2026-01-12
===========================================*/

#include <Windows.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    int num;
    printf("=====================");
    printf("(1) Downtown");
    printf("(2) Dungeon");
    printf("(3) EXIT");
    printf("=====================");
    scanf("%d", &num);

    switch (num) {
    case 1:
        //Downtown()
        break;
    case 2:
        //Dungeon()
        break;
    case 3:
        //EXIT()
        break;
    case 4:
        break;
    default:
        break;


    };

// =======================================
// mystats
// =======================================
// - 닉네임
// - 레벨
// - 체력
// - 마나
// - 공격력
// - 타입 // 0이면 user, 1이면 monster
// =======================================


    struct stats {

        char username[12]; 
        int LV;
        int HP;
        int MP;
        int Att;
        int type; // 0이면 user, 1이면 monster

    };

    typedef struct stats Stats;

     //    닉네임 LV HP MP  ATT type
    Stats user1 = { "pigeon" , 1, 5, 3, 2,   0 };

    // 1단계: 튜토리얼 
    Stats monster1 = { "애벌레", 1, 7, 0, 1, 1 };

    // 2단계: 초보 (조금 아픔) 
    Stats monster2 = { "참새", 3, 15, 2, 2, 1 };

    // 3단계: 중수 (길고양이) 
    Stats monster3 = { "길고양이", 7, 30, 5, 4, 1 };

    // 4단계: 고수 (비둘기)
    Stats monster4 = { "매", 12, 60, 10, 8, 1 };

    // 5단계: 보스 (동네 대장)
    Stats monster5 = { "독수리", 20, 150, 20, 15, 1 };

    // -------------------------------------------------------
        // [1단계 클리어 보상] 애벌레 처치 -> 참새(HP 15, ATK 2) 대비
        // -------------------------------------------------------
    strcpy(user1.username, "꿈틀대는비둘기");
    user1.LV = 3;
    user1.HP = 15;  
    user1.MP = 10;
    user1.Att = 4;  // 참새(15)를 4방에 처치 가능
    user1.type = 0;

    // -------------------------------------------------------
    // [2단계 클리어 보상] 참새 처치 -> 고양이(HP 30, ATK 4) 대비
    // -------------------------------------------------------
    strcpy(user1.username, "잭스패로우");
    user1.LV = 7;
    user1.HP = 30;  
    user1.MP = 20;
    user1.Att = 8;  // 고양이(30)를 4방에 처치 가능
    user1.type = 0;

    // -------------------------------------------------------
    // [3단계 클리어 보상] 고양이 처치 -> 매(HP 60, ATK 8) 대비
    // -------------------------------------------------------
    strcpy(user1.username, "톰과제리");
    user1.LV = 12;
    user1.HP = 80; 
    user1.MP = 40;
    user1.Att = 13; // 매(60)를 4방에 처치 가능
    user1.type = 0;

    // -------------------------------------------------------
    // [4단계 클리어 보상] 매 처치 -> 독수리(HP 150, ATK 15) 대비
    // -------------------------------------------------------
    strcpy(user1.username, "탑건매버릭");
    user1.LV = 18;
    user1.HP = 150; // 독수리 공격(15)을 13번 버팀 (보스전이라 체력 넉넉히)
    user1.Att = 25; // 독수리(150)를 6방에 처치 가능
    user1.MP = 80;
    user1.type = 0;

    // -------------------------------------------------------
    // [5단계 클리어 보상] 독수리 처치 
    // -------------------------------------------------------
    strcpy(user1.username, "이겼닭");
    user1.LV = 25;    
    user1.HP = 250;  
    user1.MP = 100;
    user1.Att = 99; 
    user1.type = 0;

    return 0;
}