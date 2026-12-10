#include <stdio.h>
#include "pr_info.h"
#include "../variable/variable.h"

void pr_info(message *m){
    if (m == NULL) {
        printf("파일이 아직 불러와지지 않았습니다.\n");
        return;
    }

    printf("%d개의 메세지, %d명이 참여했습니다.\n", total_m, total_member);
    for (int i = 0; i<total_member; i++){
        int mcnt = 0;
        char *name = sender[i];
        for (int j = 0; j<total_m; j++){
            if (m[j].id == i){mcnt++;}
        }
        printf("%s님의 메세지는 총 %d개 입니다.\n", name, mcnt);
    }
    
}
