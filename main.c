#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include "load\\load.h"

/* 실행
.\kakaoanalyzer.exe
*/

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int select;

    while(1){
        printf("\
========== 카카오톡 분석기 ==========\n\
1. 파일 불러오기\n\
2. 기본 정보 (총 메시지 수, 참여자 수)\n\
0. 종료\n");

        printf("선택 > ");
        scanf("%d", &select);
        if (select == 1){
            load("testdata\\week1_data.txt");
        }
        else if (select == 2){

        }
        else if (select == 0){
            printf("카카오 분석기를 종료합니다.\n");
            return 0;
        }
        else {
            printf("잘못된 입력입니다.\n");
            //문자 입력시 터짐
        }

        
    }


    return 0;
}