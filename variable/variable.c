#include <stdio.h>
#include "variable.h"

message* m = NULL;
char (*sender)[MAXNAMELEN];
int size_sender = 100;
int total_m = 0;
int total_member = 0;