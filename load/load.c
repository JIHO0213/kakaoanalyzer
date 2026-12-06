#include <stdio.h>
#include "load.h"
#include "..\\variable\\variable.h"

void load(char *path){
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {printf("읽기 실패"); return;} //에러 추가하기

    char tmp[1000];
    fgets(tmp, sizeof(tmp), fp);
    printf("%s", tmp);



}
