#include <Windows.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
struct stats {

    char username[20];
    int LV;
    int HP;
    int MP;
    int Att;
    int type; // 0이면 user, 1이면 monster
    int save;
};

typedef struct stats Stats;

int main(void)
{



    //    닉네임 LV HP MP  ATT type
    Stats user1 = { "비둘기" , 1, 5, 3, 2,   0,0 };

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

   // //-------------------------------------------------------
   //// [1단계 클리어 보상] 애벌레 처치 -> 참새(HP 15, ATK 2) 대비
   // //------------------------------------------------------
   // strcpy(user1.username, "꿈틀대는비둘기");
   // user1.LV = 03;
   // user1.HP = 15;
   // user1.MP = 10;
   // user1.Att = 4;  // 참새(15)를 4방에 처치 가능
   // user1.type = 0;

   // // -------------------------------------------------------
   // // [2단계 클리어 보상] 참새 처치 -> 고양이(HP 30, ATK 4) 대비
   // // -------------------------------------------------------
   // strcpy(user1.username, "잭스패로우");
   // user1.LV = 07;
   // user1.HP = 30;
   // user1.MP = 20;
   // user1.Att = 8;  // 고양이(30)를 4방에 처치 가능
   // user1.type = 0;

   // // -------------------------------------------------------
   // // [3단계 클리어 보상] 고양이 처치 -> 매(HP 60, ATK 8) 대비
   // // -------------------------------------------------------
   // strcpy(user1.username, "톰과제리");
   // user1.LV = 12;
   // user1.HP = 80;
   // user1.MP = 40;
   // user1.Att = 13; // 매(60)를 4방에 처치 가능
   // user1.type = 0;

   // // -------------------------------------------------------
   // // [4단계 클리어 보상] 매 처치 -> 독수리(HP 150, ATK 15) 대비
   // // -------------------------------------------------------
   // strcpy(user1.username, "탑건매버릭");
   // user1.LV = 18;
   // user1.HP = 150; // 독수리 공격(15)을 13번 버팀 (보스전이라 체력 넉넉히)
   // user1.Att = 25; // 독수리(150)를 6방에 처치 가능
   // user1.MP = 80;
   // user1.type = 0;

   // // -------------------------------------------------------
   // // [5단계 클리어 보상] 독수리 처치 
   // // -------------------------------------------------------
   // strcpy(user1.username, "이겼닭");
   // user1.LV = 25;
   // user1.HP = 250;
   // user1.MP = 100;
   // user1.Att = 99;
   // user1.type = 0;

    int saveCheck = 0;

    // 1. 세이브 파일 확인
    FILE* fp = fopen("save", "r");
    if (fp != NULL) {
        fscanf(fp, "%d", &saveCheck);
        fclose(fp);
    }
    else {
        printf("세이브 파일이 없습니다. 새로 시작합니다.\n");
        // 파일이 없으면 saveCheck는 0인 상태 그대로 유지
    }
    if (saveCheck == 1) {
        printf("데이터 로드(1): 꿈틀대는비둘기\n");
        strcpy(user1.username, "꿈틀대는비둘기");
        user1.LV = 3; 
        user1.HP = 15; 
        user1.MP = 10; 
        user1.Att = 4;
        user1.save = 1;
    }
    else if (saveCheck == 2) {
        printf("데이터 로드(2): 잭스패로우\n");
        strcpy(user1.username, "잭스패로우");
        user1.LV = 7; 
        user1.HP = 30; 
        user1.MP = 20; 
        user1.Att = 8;
        user1.save = 2;
    }
    else if (saveCheck == 3) {
        printf("데이터 로드(3): 톰과제리\n");
        strcpy(user1.username, "톰과제리");
        user1.LV = 12; 
        user1.HP = 80; 
        user1.MP = 40; 
        user1.Att = 13;
        user1.save = 3;
    }
    else if (saveCheck == 4) {
        printf("데이터 로드(4): 탑건매버릭\n");
        strcpy(user1.username, "탑건매버릭");
        user1.LV = 18; 
        user1.HP = 150; 
        user1.MP = 80; 
        user1.Att = 25;
        user1.save = 4;
    }
    else if (saveCheck == 5) {
        printf("데이터 로드(5): 이겼닭\n");
        strcpy(user1.username, "이겼닭");
        user1.LV = 25; 
        user1.HP = 250; 
        user1.MP = 100; 
        user1.Att = 99;
        user1.save = 5;
    }
    else {
        printf("저장된 데이터가 없어 기본 상태로 시작합니다.\n");
         strcpy(user1.username, "비둘기");
         user1.LV = 1;
         user1.HP = 5;
         user1.MP = 3;
         user1.Att = 2;
        user1.save = 0;
    }

    while (1)
    {
        int nowmonsterhp1 = monster1.HP;
        int nowmonsterhp2 = monster2.HP;
        int nowmonsterhp3 = monster3.HP;
        int nowmonsterhp4 = monster4.HP;
        int nowmonsterhp5 = monster5.HP;
        int nowuserhp = user1.HP;
        int nowusermp = user1.MP;

        int num;
        printf("=====================\n");
        printf("대결 상대를 고르시오.\n");
        printf("(1) 상추킬러 애벌레\n");
        printf("(2) 방앗간 들린 참새\n");
        printf("(3) 새촘한 길고양이\n");
        printf("(4) 매서운 매\n");
        printf("(5) 오형제 독수리\n");
        printf("(6) RESET\n");
        printf("(7) EXIT\n");
        printf("=====================\n");
        scanf("%d", &num);

        switch (num) {
        case 1:
        {
            monster1.HP = 7;
            int nowuserhp = user1.HP;
            int nowusermp = user1.MP;

            while (1)
            {
                int select;

                system("cls");
                // ====================================================
                // [상단] 몬스터 영역
                // ====================================================
                printf("\n");
                printf("  %s\n", monster1.username);
                printf("  LV:%d\n", monster1.LV);

                printf("  HP:  (%d/%d)\n", monster1.HP, nowmonsterhp1);
                printf(" ------------------------------\n");
                printf("\n");
                printf("               ( _ ) \n");
                printf("              ( _ ) \n");
                printf("             ( _ ) \n");
                printf("            ( _ ) \n");
                printf("           (o_o) \n");
                printf("\n\n");

                // ====================================================
                // [중단] 플레이어 영역
                // ====================================================
                printf(" %s\n", user1.username);
                printf("  LV:%d\n", user1.LV);
                // %d 자리에 내 체력 변수가 들어감
                printf("  HP:  (%d/%d)\n", user1.HP, nowuserhp);
                printf("  MP:  (%d/%d)\n", user1.MP, nowusermp);
                printf(" ===============================\n");
                printf(" \n");
                printf("    __\n");
                printf("   /o o\\   \n");
                printf("   \\ > /\n");
                printf("    ~~ \n");
                printf(" \n");
                printf(" ===============================\n");

                // ====================================================
                // [하단] 메뉴 영역
                // ====================================================
                printf(" ====================================================\n");
                printf("|                                                    |\n");
                printf("|  1. 공격하기 (Attack)    2. 스킬 (Skills)          |\n");
                printf("|  3. 도망가기 (Run)       4. 대기 (Wait)            |\n");
                printf("|                                                    |\n");
                printf(" ====================================================\n");
                printf("  > 명령을 선택하세요 : ");

                scanf("%d", &select);

                if (select == 1) {
                    monster1.HP -= user1.Att;
                    if (monster1.HP >= 0) {
                        user1.HP -= monster1.Att;
                        printf("  >> 으악! 몬스터가 반격했습니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 2) {
                    if (user1.MP <= (user1.MP * 0.1)) {
                        printf("마나가 부족합니다.");
                        Sleep(1000);
                    }
                    else {
                        monster1.HP -= user1.Att * 2;
                        user1.HP -= monster1.Att;
                        printf("  >> 두번 찌르기!!\n");
                        user1.MP = user1.MP - (user1.MP * 0.1);
                        user1.HP -= monster1.Att;
                        printf("  >> 으악! 몬스터가 반격했습니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 3) {
                    printf("도망쳤다!!\n");
                    break;
                }
                else if (select == 4) {
                    printf("상태를 지켜봤다\n");
                    user1.HP = user1.HP + (monster1.Att / 2);
                    Sleep(1000);
                }
                if (user1.HP <= 0) {
                    printf("눈 앞이 깜깜해진다..\n");
                    break;
                }

                if (monster1.HP <= 0) {
                    strcpy(user1.username, "꿈틀대는비둘기");
                    user1.LV = 03;
                    user1.HP = 15;
                    user1.MP = 10;
                    user1.Att = 4;
                    user1.type = 0;
                    user1.save = 1;
                    printf("몬스터를 처치했다!\n");
                    printf("-----------------------------------\n");
                    printf("[1단계 클리어 보상] 애벌레 처치    \n");
                    printf("-----------------------------------\n");
                    printf("칭호: %s\n", user1.username);
                    printf(" LV: %d\n", user1.LV);
                    printf(" HP: %d\n", user1.HP);
                    printf(" MP: %d\n", user1.MP);
                    printf(" Att: %d\n", user1.Att);
                    printf("-----------------------------------\n");

                    FILE* saveFile = fopen("save", "w");

                    if (saveFile != NULL) {
                        fprintf(saveFile, "%d", user1.save);
                        fclose(saveFile);
                        printf("게임을 저장했습니다. (save=%d)\n", user1.save);
                    }
                    else {
                        printf("저장에 실패했습니다.\n");
                    }
                    break;
                }

            }
        }
        break;
        case 2:
        {
            monster2.HP = 15;
            int nowuserhp = user1.HP;
            int nowusermp = user1.MP;

            while (1)
            {


                int select;

                system("cls");
                // ====================================================
                // [상단] 몬스터 영역
                // ====================================================
                printf("\n");
                printf("  %s\n", monster2.username);
                printf("  LV:%d\n", monster2.LV);
                // %d 자리에 몬스터 체력 변수가 들어감
                printf("  HP:  (%d/%d)\n", monster2.HP, nowmonsterhp2);
                printf(" ------------------------------\n");
                printf("\n");
                printf("                         __\n");
                printf("                        (o>  < 짹짹!\n");
                printf("                       ///\\\n");
                printf("                       \"  \"\n");
                printf("\n\n");

                // ====================================================
                // [중단] 플레이어 영역
                // ====================================================
                printf(" %s\n", user1.username);
                printf("  LV:%d\n", user1.LV);

                printf("  HP:  (%d/%d)\n", user1.HP, nowuserhp);
                printf("  MP:  (%d/%d)\n", user1.MP, nowusermp);
                printf(" ===============================\n");
                printf(" \n");
                printf("    __\n");
                printf("   /o o\\   \n");
                printf("   \\ > /\n");
                printf("    ~~ \n");
                printf(" \n");
                printf(" ===============================\n");

                // ====================================================
                // [하단] 메뉴 영역
                // ====================================================
                printf(" ====================================================\n");
                printf("|                                                    |\n");
                printf("|  1. 공격하기 (Attack)    2. 스킬 (Skills)          |\n");
                printf("|  3. 도망가기 (Run)       4. 대기 (Wait)            |\n");
                printf("|                                                    |\n");
                printf(" ====================================================\n");
                printf("  > 명령을 선택하세요 : ");

                scanf("%d", &select);

                if (select == 1) {
                    monster2.HP -= user1.Att;
                    if (monster2.HP >= 0) {
                        user1.HP -= monster2.Att;
                        printf("  >> 으악! 참새가 쪼아댑니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 2) {
                    if (user1.MP <= (user1.MP * 0.1)) {
                        printf("마나가 부족합니다.");
                        Sleep(1000);
                    }
                    else {
                        monster2.HP -= user1.Att * 2;
                        user1.HP -= monster2.Att;
                        printf("  >> 두번 찌르기!!\n");
                        user1.MP = user1.MP - (user1.MP * 0.1);
                        user1.HP -= monster2.Att;
                        printf("  >> 으악! 참새가 반격했습니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 3) {
                    printf("도망쳤다!!\n");
                    break;
                }
                else if (select == 4) {
                    printf("상태를 지켜봤다\n");
                    user1.HP = user1.HP + (monster2.Att / 2);
                    Sleep(1000);
                }
                if (user1.HP <= 0) {
                    printf("눈 앞이 깜깜해진다..\n");
                    break;
                }
                if (monster2.HP <= 0) {
                    strcpy(user1.username, "잭스패로우");
                    user1.LV = 07;
                    user1.HP = 30;
                    user1.MP = 20;
                    user1.Att = 8;
                    user1.type = 0;
                    user1.save = 2;
                    printf("참새를 처치했다!\n");
                    printf("-----------------------------------\n");
                    printf("[2단계 클리어 보상] 참새 처치    \n");
                    printf("-----------------------------------\n");
                    printf("칭호: %s\n", user1.username);
                    printf(" LV: %d\n", user1.LV);
                    printf(" HP: %d\n", user1.HP);
                    printf(" MP: %d\n", user1.MP);
                    printf(" Att: %d\n", user1.Att);
                    printf("-----------------------------------\n");

                    FILE* saveFile = fopen("save", "w");

                    if (saveFile != NULL) {
                        fprintf(saveFile, "%d", user1.save);
                        fclose(saveFile);
                        printf("게임을 저장했습니다. (save=%d)\n", user1.save);
                    }
                    else {
                        printf("저장에 실패했습니다.\n");
                    }
                    break;
                }

            }
        }break;
        case 3:
        {
            monster3.HP = 30;
            int nowuserhp = user1.HP;
            int nowusermp = user1.MP;

            while (1)
            {


                int select;

                system("cls");
                // ====================================================
                // [상단] 몬스터 영역
                // ====================================================
                printf("\n");
                printf("  %s\n", monster3.username);
                printf("  LV:%d\n", monster3.LV);
                printf("  HP:  (%d/%d)\n", monster3.HP, nowmonsterhp3);
                printf("\n");
                printf("                         /\\_/\\\n");
                printf("                        ( o.o )  < 하악! (츄르 없냐?)\n");
                printf("                        (  _  )\n");
                printf("                         > ^ <\n");
                printf("\n\n");

                // ====================================================
                // [중단] 플레이어 영역
                // ====================================================
                printf(" %s\n", user1.username);
                printf("  LV:%d\n", user1.LV);

                printf("  HP:  (%d/%d)\n", user1.HP, nowuserhp);
                printf("  MP:  (%d/%d)\n", user1.MP, nowusermp);
                printf(" ===============================\n");
                printf(" \n");
                printf("    __\n");
                printf("   /o o\\   \n");
                printf("   \\ > /\n");
                printf("    ~~ \n");
                printf(" \n");
                printf(" ===============================\n");

                // ====================================================
                // [하단] 메뉴 영역
                // ====================================================
                printf(" ====================================================\n");
                printf("|                                                    |\n");
                printf("|  1. 공격하기 (Attack)    2. 스킬 (Skills)          |\n");
                printf("|  3. 도망가기 (Run)       4. 대기 (Wait)            |\n");
                printf("|                                                    |\n");
                printf(" ====================================================\n");
                printf("  > 명령을 선택하세요 : ");

                scanf("%d", &select);

                if (select == 1) {
                    monster3.HP -= user1.Att;
                    if (monster3.HP >= 0) {
                        user1.HP -= monster3.Att;
                        printf("  >> 으악! 고양이가 햘켜댑니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 2) {
                    if (user1.MP <= (user1.MP * 0.1)) {
                        printf("마나가 부족합니다.");
                        Sleep(1000);
                    }
                    else {
                        monster3.HP -= user1.Att * 2;
                        user1.HP -= monster3.Att;
                        printf("  >> 두번 찌르기!!\n");
                        user1.MP = user1.MP - (user1.MP * 0.1);
                        user1.HP -= monster3.Att;
                        printf("  >> 으아악! 고양이가 반격했습니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 3) {
                    printf("도망쳤다!!\n");
                    break;
                }
                else if (select == 4) {
                    printf("상태를 지켜봤다\n");
                    user1.HP = user1.HP + (monster3.Att / 2);
                    Sleep(1000);
                }
                if (user1.HP <= 0) {
                    printf("눈 앞이 깜깜해진다..\n");
                    break;
                }
                if (monster3.HP <= 0) {
                    strcpy(user1.username, "톰과제리");
                    user1.LV = 12;
                    user1.HP = 80;
                    user1.MP = 40;
                    user1.Att = 13;
                    user1.type = 0;
                    user1.save = 3;
                    printf("고양이를 처치했다!\n");
                    printf("-----------------------------------\n");
                    printf("[3단계 클리어 보상] 고양이 처치    \n");
                    printf("-----------------------------------\n");
                    printf("칭호: %s\n", user1.username);
                    printf(" LV: %d\n", user1.LV);
                    printf(" HP: %d\n", user1.HP);
                    printf(" MP: %d\n", user1.MP);
                    printf(" Att: %d\n", user1.Att);
                    printf("-----------------------------------\n");

                    FILE* saveFile = fopen("save", "w");

                    if (saveFile != NULL) {
                        fprintf(saveFile, "%d", user1.save);
                        fclose(saveFile);
                        printf("게임을 저장했습니다. (save=%d)\n", user1.save);
                    }
                    else {
                        printf("저장에 실패했습니다.\n");
                    }
                    break;
                }

            }
        }
        break;
        case 4:
        {
            monster4.HP = 60;
            int nowuserhp = user1.HP;
            int nowusermp = user1.MP;

            while (1)
            {


                int select;

                system("cls");
                // ====================================================
                // [상단] 몬스터 영역
                // ====================================================
                printf("\n");
                printf("  %s\n", monster4.username);
                printf("  LV:%d\n", monster4.LV);

                printf("  HP:  (%d/%d)\n", monster4.HP, nowmonsterhp4);
                printf("\n");
                printf("                          ,_, \n");
                printf("                         (o,>   < 쒸익! (날카로운 눈빛)\n");
                printf("                         /  \\\n");
                printf("                        (____)\n");
                printf("                         \"  \"\n");
                printf("\n\n");

                // ====================================================
                // [중단] 플레이어 영역
                // ====================================================
                printf(" %s\n", user1.username);
                printf("  LV:%d\n", user1.LV);

                printf("  HP:  (%d/%d)\n", user1.HP, nowuserhp);
                printf("  MP:  (%d/%d)\n", user1.MP, nowusermp);
                printf(" ===============================\n");
                printf(" \n");
                printf("    __\n");
                printf("   /o o\\   \n");
                printf("   \\ > /\n");
                printf("    ~~ \n");
                printf(" \n");
                printf(" ===============================\n");

                // ====================================================
                // [하단] 메뉴 영역
                // ====================================================
                printf(" ====================================================\n");
                printf("|                                                    |\n");
                printf("|  1. 공격하기 (Attack)    2. 스킬 (Skills)          |\n");
                printf("|  3. 도망가기 (Run)       4. 대기 (Wait)            |\n");
                printf("|                                                    |\n");
                printf(" ====================================================\n");
                printf("  > 명령을 선택하세요 : ");

                scanf("%d", &select);

                if (select == 1) {
                    monster4.HP -= user1.Att;
                    if (monster4.HP >= 0) {
                        user1.HP -= monster4.Att;
                        printf("  >> 매 선생이 쪼아댑니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 2) {
                    if (user1.MP <= (user1.MP * 0.1)) {
                        printf("마나가 부족합니다.");
                        Sleep(1000);
                    }
                    else {
                        monster4.HP -= user1.Att * 2;
                        user1.HP -= monster4.Att;
                        printf("  >> 두번 찌르기!!\n");
                        user1.MP = user1.MP - (user1.MP * 0.1);
                        user1.HP -= monster4.Att;
                        printf("  >> 으악! 매 선생이 반격했습니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 3) {
                    printf("도망쳤다!!\n");
                    break;
                }
                else if (select == 4) {
                    printf("상태를 지켜봤다\n");
                    user1.HP = user1.HP + (monster4.Att / 2);
                    Sleep(1000);
                }
                if (user1.HP <= 0) {
                    printf("눈 앞이 깜깜해진다..\n");
                    break;
                }
                if (monster4.HP <= 0) {
                    strcpy(user1.username, "탑건매버릭");
                    user1.LV = 18;
                    user1.HP = 150; // 독수리 공격(15)을 13번 버팀 (보스전이라 체력 넉넉히)
                    user1.Att = 25; // 독수리(150)를 6방에 처치 가능
                    user1.MP = 80;
                    user1.type = 0;
                    user1.save = 4;
                    printf("매를 처치했다!\n");
                    printf("-----------------------------------\n");
                    printf("[4단계 클리어 보상] 매 처치    \n");
                    printf("-----------------------------------\n");
                    printf("칭호: %s\n", user1.username);
                    printf(" LV: %d\n", user1.LV);
                    printf(" HP: %d\n", user1.HP);
                    printf(" MP: %d\n", user1.MP);
                    printf(" Att: %d\n", user1.Att);
                    printf("-----------------------------------\n");

                    FILE* saveFile = fopen("save", "w");

                    if (saveFile != NULL) {
                        fprintf(saveFile, "%d", user1.save);
                        fclose(saveFile);
                        printf("게임을 저장했습니다. (save=%d)\n", user1.save);
                    }
                    else {
                        printf("저장에 실패했습니다.\n");
                    }
                    break;
                }

            }
        }
        break;
        case 5:
        {
            monster5.HP = 150;

            int nowuserhp = user1.HP;
            int nowusermp = user1.MP;

            while (1)
            {
                int select;

                system("cls");
                // ====================================================
                // [상단] 몬스터 영역
                // ====================================================
                printf("\n");
                printf("  %s\n", monster5.username);
                printf("  LV:%d\n", monster5.LV);

                printf("  HP:  (%d/%d)\n", monster5.HP, nowmonsterhp5);
                printf(" ------------------------------\n");
                printf("\n");
                printf("                        ,___,\n");
                printf("                       ( O V O )  < 크아악! (압도적 위엄)\n");
                printf("                       /)_ _(\\\n");
                printf("                      // / \\ \\\\\n");
                printf("                     \" \"   \" \"\n");
                printf("\n\n");

                // ====================================================
                // [중단] 플레이어 영역
                // ====================================================
                printf(" %s\n", user1.username);
                printf("  LV:%d\n", user1.LV);

                printf("  HP:  (%d/%d)\n", user1.HP, nowuserhp);
                printf("  MP:  (%d/%d)\n", user1.MP, nowusermp);
                printf(" ===============================\n");
                printf(" \n");
                printf("    __\n");
                printf("   /o o\\   \n");
                printf("   \\ > /\n");
                printf("    ~~ \n");
                printf(" \n");
                printf(" ===============================\n");

                // ====================================================
                // [하단] 메뉴 영역
                // ====================================================
                printf(" ====================================================\n");
                printf("|                                                    |\n");
                printf("|  1. 공격하기 (Attack)    2. 스킬 (Skills)          |\n");
                printf("|  3. 도망가기 (Run)       4. 대기 (Wait)            |\n");
                printf("|                                                    |\n");
                printf(" ====================================================\n");
                printf("  > 명령을 선택하세요 : ");

                scanf("%d", &select);

                if (select == 1) {
                    monster5.HP -= user1.Att;
                    if (monster5.HP >= 0) {
                        user1.HP -= monster5.Att;
                        printf("  >> 독수리가 돌을 던집니다!!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 2) {
                    if (user1.MP <= (user1.MP * 0.1)) {
                        printf("마나가 부족합니다.");
                        Sleep(1000);
                    }
                    else {
                        monster5.HP -= user1.Att * 2;
                        user1.HP -= monster5.Att;
                        printf("  >> 두번 찌르기!!\n");
                        user1.MP = user1.MP - (user1.MP * 0.1);
                        user1.HP -= monster5.Att;
                        printf("  >> 독수리가 반격했습니다!\n");
                    }
                    Sleep(1000);
                }
                else if (select == 3) {
                    printf("도망쳤다!!\n");
                    break;
                }
                else if (select == 4) {
                    printf("상태를 지켜봤다\n");
                    user1.HP = user1.HP + (monster5.Att / 2);
                    Sleep(1000);
                }
                if (user1.HP <= 0) {
                    printf("눈 앞이 깜깜해진다..\n");
                    break;
                }
                if (monster5.HP <= 0) {
                    strcpy(user1.username, "이겼닭");
                    user1.LV = 25;
                    user1.HP = 250;
                    user1.MP = 100;
                    user1.Att = 99;
                    user1.type = 0;
                    user1.save = 5;
                    printf("독수리를 처치했다!\n");
                    printf("-----------------------------------\n");
                    printf("[5단계 클리어 보상] 고양이 처치    \n");
                    printf("-----------------------------------\n");
                    printf("칭호: %s\n", user1.username);
                    printf(" LV: %d\n", user1.LV);
                    printf(" HP: %d\n", user1.HP);
                    printf(" MP: %d\n", user1.MP);
                    printf(" Att: %d\n", user1.Att);
                    printf("-----------------------------------\n");
                    FILE* saveFile = fopen("save", "w");

                    if (saveFile != NULL) {
                        fprintf(saveFile, "%d", user1.save);
                        fclose(saveFile);
                        printf("게임을 저장했습니다. (save=%d)\n", user1.save);
                    }
                    else {
                        printf("저장에 실패했습니다.\n");
                    }
                    break;
                }

            }
        }
        break;

        case 6:
        {
            strcpy(user1.username, "비둘기");
            user1.LV = 1;
            user1.HP = 5;
            user1.MP = 3;
            user1.Att = 2;
            user1.save = 0;
            FILE* saveFile = fopen("save", "w");

            if (saveFile != NULL) {
                fprintf(saveFile, "%d", user1.save);
                fclose(saveFile);
                printf("게임을 저장했습니다. (save=%d)\n", user1.save);
            }
            else printf("저장에 실패했습니다.\n");
        }
        break;

        case 7:
        {
            //main();
            return 0;
        }
    }
}
return 0;
}
