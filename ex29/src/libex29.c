#include <stdio.h>
#include <ctype.h>
#include "dbg.h"


int print_a_message(const char *msg)
{
    printf("A STRING: %s\n", msg);

    return 0;
}


int uppercase(const char *msg, size_t len)   //fix bug using length
{
    size_t i = 0;
    check(len > 0,"wrong input length");
    // BUG: \0 termination problems
    for(i = 0; i < len; i++) {
        printf("%c", toupper((unsigned char)msg[i]));
    }

    printf("\n");

    return 0;

error:
    return -1;
}

int lowercase(const char *msg, size_t len)     //same way to fix1
{
    size_t i = 0;
    check(len > 0,"wrong length");
    // BUG: \0 termination problems
    for(i = 0; i < len; i++) {
        printf("%c", tolower((unsigned char)msg[i]));
    }

    printf("\n");

    return 0;

error:
    return -1;

}

int fail_on_purpose(const char */*msg*/)
{
    return 1;
}