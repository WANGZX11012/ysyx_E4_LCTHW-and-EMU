#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include "dbg.h"

#define MAX_DATA 100

int scan_string(char **out_string)
{
    *out_string = calloc(1,MAX_DATA);
    check_mem(*out_string);

    char *result = fgets(*out_string,MAX_DATA,stdin);
    check(*result != NULL,"Input error") 
    return 0;

error:
    if(*out_string) free(*out_string);
    *out_string = NULL;
    return -1;
}

int scan_int(int *in_int)
{
    char *tmp = NULL;
    int rc = scan_string(&tmp);
    check(rc == 0,"Input int error");

    *in_int = atoi(*tmp);

    free(*tmp);
    
    return 0;

error:
    if(*tmp) free(*tmp);
    *tmp = NULL;
    return -1;
}


int myscan(const char *fmt,...)
{
    



}