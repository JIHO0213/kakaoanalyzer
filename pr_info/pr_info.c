#include <stdio.h>
#include "pr_info.h"
#include "..\\variable\\variable.h"

void pr_info(message *m){
    printf("%d개의 메세지, %d명이 참여했습니다.", total_m, total_member);
    //~~~님의 메세지는 총 ~개,
    //~~~님의 메세지는 총 ~개, 
    //~~~님의 메세지는 총 ~개입니다.
}
