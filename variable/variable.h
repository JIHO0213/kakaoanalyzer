#pragma once


//메세지 한 건
typedef struct{
    //전송자, 동적 할당
    char *sender;  
    //날짜 및 시각, 202612062207 형식
    long long int time; 
    //내용, 동적 할당 1000 후 재조정
    char *data; 
}message;

//메세지 배열
extern message* m; 


//총 글자수
//한 txt마다 새로 계산? 구조체에 포함?
extern int total_m;
extern int total_member;