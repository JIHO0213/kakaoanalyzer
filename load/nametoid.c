#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nametoid.h"
#include "../variable/variable.h"


//이름을 받으면 전송자 배열에 추가하고, id를 반환
int nametoid(char *name){ 
    int id = 0, isdp = 0;
    for (;id<total_member;id++){
        if (strcmp(sender[id], name) == 0){
            isdp = 1; break;
        }
    }
    
    if (isdp) {
        return id;
    }
    else {
        strcpy(sender[total_member], name);
        total_member++;
        if (total_member >= size_sender){
            size_sender += 10;
            sender = realloc(sender, size_sender*MAXNAMELEN);
            if (sender == NULL){printf("메모리 할당에 실패했습니다.\n"); return -1;}
        }
        return total_member-1;
    }
}

