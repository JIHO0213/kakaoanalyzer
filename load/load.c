#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "load.h"
#define INITIALM 100

#include "..\\variable\\variable.h"

message *load(char *path){
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {printf("읽기 실패"); return NULL;} //에러 추가하기

    int msize = INITIALM;
    message *m = malloc(msize*sizeof(message));
    int total_m = 0;
    int ismessage;
    int istime;
    char *tmp_tok;
    long long int ymd;
    char tmp[1000];
    for (int i = 0; i<2; i++){ //기본 세줄은 메세지 아님
        fgets(tmp, sizeof(tmp), fp);
    }
    
    /*
    --------------- 2026년 11월 1일 일요일 ---------------
    */
    fgets(tmp, sizeof(tmp), fp);
    while (fgets(tmp, sizeof(tmp), fp) != NULL){
        ismessage = 0;
        istime = 0;

        if (strchr(tmp, '[') && strchr(strchr(tmp,'[')+1, '[')){
            ismessage = 1;
            m[total_m-1].data[strlen(m[total_m-1].data)-1] = '\0';
        }
        else if (strncmp(tmp, "---------------", 15) == 0){
            istime = 1;
            
        }


        if (istime){
            tmp_tok = strtok(tmp, " ");
            tmp_tok = strtok(NULL, " "); // "2026년"
            ymd = atoll(tmp_tok)*10000*10000; //와 atoi 반환값이 int라 문제여씅ㅁ
            tmp_tok = strtok(NULL, " ");
            ymd += atoll(tmp_tok)*10000*100;
            tmp_tok = strtok(NULL, " ");
            ymd += atoll(tmp_tok)*10000;
            
        }
        else if (ismessage){
            m[total_m].time = ymd;
            tmp_tok = strtok(tmp, "]") + 1; // "[윤태민" -> "윤태민" p+1
            //printf("%s\n", tmp_tok);
            m[total_m].sender = malloc((strlen(tmp_tok)+1));
            strcpy(m[total_m].sender, tmp_tok);

            tmp_tok = strtok(NULL, "]") + 2; // " [오후 2:42" -> "오후 2:42" p+2
            m[total_m].time += atoll(tmp_tok+7)*100 + atoll(tmp_tok+10);
            if (strncmp(tmp_tok, "오후", 7)) m[total_m].time += 1200;

            tmp_tok = strtok(NULL, "") + 1; // " 근데 첫눈 왔어\n" -> "근데 첫눈 왔어\n" p+1
            m[total_m].data = malloc(strlen(tmp_tok)+1 );
            strcpy(m[total_m].data, tmp_tok);
            
            //printf("%s %012lld \n data : \'%s\'\n", m[total_m].sender, m[total_m].time, m[total_m].data);
        
            total_m++;
            if (total_m >= msize){msize += 10; m = realloc(m, msize*sizeof(message));} // 재할당
        }
        else{
            int len = strlen(m[total_m-1].data);
            m[total_m-1].data = realloc(m[total_m-1].data, strlen(tmp)+len+1);
            strcat(m[total_m-1].data, tmp);
        }
    }

    return m;
    /* for (int i = 0; i<total_m; i += 100){
        printf("%s %012lld \n data : \'%s\'\n", m[i].sender, m[i].time, m[i].data);
    } */
    
    
    
    //printf("%s", tmp);



}
