#define MAXNAMELEN 100
#pragma once


//메세지 한 건
typedef struct{
    //전송자, 동적 할당 sender -> int id?
    int id;
    //날짜 및 시각, 202612062207 형식
    long long int time; 
    //내용, 동적 할당 1000 후 재조정
    char *data; 
}message;


//메세지 배열
extern message* m; 

//총 글자수
//한 txt마다 새로 계산? 구조체에 포함?
extern char (*sender)[MAXNAMELEN]; //전송자명 배열, id를 인덱스로 접근
extern int size_sender;
extern int total_m; //총 메세지 수
extern int total_member; // 총 참여자 수
