#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "load.h"
#include "nametoid.h"
#define INITIALM 100
#include "../variable/variable.h"

message *load(char *path){
    
    if (m != NULL) {printf("이미 로드되었습니다.\n"); return m;}
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {printf("파일을 불러오는데 실패했습니다.\n"); return NULL;} //에러 추가하기

    int msize = INITIALM;
    int ismessage, istime;
    char *tmp_tok;
    long long int ymd;
    char tmp[1000];

    m = malloc(msize*sizeof(message));
    if (m == NULL) {printf("m : 메모리 할당에 실패했습니다.\n"); return NULL;}
    sender = malloc(size_sender*MAXNAMELEN);
    if (sender == NULL) {printf("sender : 메모리 할당에 실패했습니다.\n"); return NULL;}
    
    for (int i = 0; i<2; i++){ //기본 세줄은 메세지 아님
        fgets(tmp, sizeof(tmp), fp);
    }
    
    fgets(tmp, sizeof(tmp), fp); // 첫 날짜변경선 전 공백


    while (fgets(tmp, sizeof(tmp), fp) != NULL){
        ismessage = 0, istime = 0;

        if (strchr(tmp, '[') && strchr(strchr(tmp,'[')+1, '[')){
            ismessage = 1; //이 줄이 메세지?
        }
        else if (strncmp(tmp, "---------------", 15) == 0){
            istime = 1; //이 줄이 시간?
            if(total_m > 0) m[total_m-1].data[strlen(m[total_m-1].data)-1] = '\0';
            //시간 줄 전 공백 제거
        }


        if (istime){
            tmp_tok = strtok(tmp, " ");
            tmp_tok = strtok(NULL, " "); // "2026년"
            ymd = atoll(tmp_tok)*10000*10000; //와 atoi 반환값이 int라 문제여씅ㅁ
            tmp_tok = strtok(NULL, " "); // "11월"
            ymd += atoll(tmp_tok)*10000*100;
            tmp_tok = strtok(NULL, " "); // "1일"
            ymd += atoll(tmp_tok)*10000;
            
        }
        else if (ismessage){    
            //id
            tmp_tok = strtok(tmp, "]") + 1; // "[윤태민" -> "윤태민" p+1
            m[total_m].id = nametoid(tmp_tok);
            if (m[total_m].id == -1) {printf("오류 발생"); return NULL;} 
            
            //time
            m[total_m].time = ymd;
            tmp_tok = strtok(NULL, "]") + 2; // " [오후 2:42" -> "오후 2:42" p+2
            char ampm[10];
            int hour, minute;
            sscanf(tmp_tok, "%9s %d:%d", ampm, &hour, &minute); // "오후 2:42" -> "오후", 2, 42
            if (strcmp(ampm, "오후") == 0 && hour != 12) hour += 12; // 오후 2시 -> 14시, 오후 12시는 그대로
            if (strcmp(ampm, "오전") == 0 && hour == 12) hour = 0;   // 오전 12시 -> 0시
            m[total_m].time += hour*100 + minute;

            //data
            tmp_tok = strtok(NULL, "") + 1; // " 근데 첫눈 왔어\n" -> "근데 첫눈 왔어\n" p+1
            m[total_m].data = malloc(strlen(tmp_tok)+1 );
            if (m[total_m].data == NULL) {printf("data : 메모리 할당에 실패했습니다.\n"); return NULL;}
            strcpy(m[total_m].data, tmp_tok);
                    
            total_m++;
            if (total_m >= msize){ //message 배열 재할당
                msize += 10; 
                m = realloc(m, msize*sizeof(message));
                if (m == NULL) {printf("realloc : 메모리 할당에 실패했습니다.\n"); return NULL;}
            } 
        }
        else{ //여러줄 입력인 경우
            int len = strlen(m[total_m-1].data);
            m[total_m-1].data = realloc(m[total_m-1].data, strlen(tmp)+len+1);
            if (m[total_m-1].data == NULL) {printf("realloc : 메모리 할당에 실패했습니다.\n"); return NULL;}
            strcat(m[total_m-1].data, tmp);
        }
    }
    /* for (int i = 0; i<total_m; i += 1000){
        printf("%d %012lld \n data : \'%s\'\n", m[i].id, m[i].time, m[i].data);
    }  */
    printf("불러오기 성공했습니다.\n");
    fclose(fp);
    return m;
}
