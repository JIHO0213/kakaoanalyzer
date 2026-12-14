#include <stdio.h>
#include <windows.h>
#include "variable/variable.h"
#include "load/load.h"
#include "error/error.h"
#include "pr_info/pr_info.h"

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
        if (scanf("%d", &select) != 1) select = -1; // 숫자가 아니면 잘못된 입력으로 처리
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF); // 입력 버퍼에 남은 글자 버리기
        if (ch == EOF) select = 0; // 입력이 끝나면 종료
        if (select == 1){ //불러오기
            m = load("testdata\\week1_data.txt");
        }
        else if (select == 2){ //기본 정보 출력
            pr_info(m);
        }
        else if (select == 0){ //종료
            printf("카카오 분석기를 종료합니다.\n");
            freeall(m);
            return 0;
        }
        else {
            printf("잘못된 입력입니다.\n");
        }

        
    }


    return 0;
}