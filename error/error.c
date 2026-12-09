#include <stdio.h>
#include "error.h"
#include "..\\variable\\variable.h"
/*
오류 종류
1. 입력 범위 초과
2. 메모리 초과 
*/
void freeall(message *m){
    for (int i = 0; i<total_m; i++){
        free(m[i].sender);
        free(m[i].data);
    }
    free(m);
}