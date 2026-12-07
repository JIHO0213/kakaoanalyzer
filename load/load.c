#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "load.h"
#include "..\\variable\\variable.h"

void load(char *path){
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {printf("읽기 실패"); return;} //에러 추가하기


    message *m = malloc(100*sizeof(message *));
    int m_num = 0;
    int date = 0;
    
    char tmp[1000];
    for (int i = 0; i<3; i++){ //기본 세줄은 메세지 아님
        fgets(tmp, sizeof(tmp), fp);
    }
    fgets(tmp, sizeof(tmp), fp); // 날짜
    char *tmp_tok = strtok(tmp, " ");
    tmp_tok = strtok(NULL, " ")+1;
    m[m_num].time = atoi(tmp_tok)*10000*10000;
    /*
    --------------- 2026년 11월 1일 일요일 ---------------
    */

    m[m_num].time = 0;
    for (int i = 0; i<10; i++){
        fgets(tmp, sizeof(tmp), fp);
        *tmp_tok = strtok(tmp, "]") + 1; // "[윤태민" -> "윤태민" p+1
        m[m_num].sender = malloc((strlen(tmp_tok)+1));
        strcpy(m[m_num].sender, tmp_tok);
        tmp_tok = strtok(NULL, "]") + 2; // " [오후 2:42" -> "오후 2:42" p+2

        date = 0;
        if (strncmp(tmp_tok, "오후", 7)) date += 1200;
        date += atoi(tmp_tok+7)*100 + atoi(tmp_tok+10);
        m[m_num].time = date;

        tmp_tok = strtok(NULL, "\n") + 1; // " 근데 첫눈 왔어" -> "근데 첫눈 왔어" p+1
        m[m_num].data = malloc(strlen(tmp_tok)+1);
        strcpy(m[m_num].data, tmp_tok);
        
        printf("%s %012lld %s\n", m[m_num].sender, m[m_num].time, m[m_num].data);
        m_num++;
    }
    
    //printf("%s", tmp);



}
