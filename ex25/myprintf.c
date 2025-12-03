#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include "dbg.h"

int my_printf(const char *fmt, ...)
{
    va_list args;
    va_start(args,fmt);
    
    for(int i = 0; fmt[i]!='\0'; i++)
    {
        if(fmt[i] == '%')
        {   
            i++;
            switch (fmt[i])
            {
            case 's':
                char *out_s = va_arg(args, char *);
                printf("%s",out_s);
                break;
            
            case 'd':
                int out_int = va_arg(args, int );
                printf("%d",out_int);
                break;

            case 'c':
                char out_c = va_arg(args, int );
                printf("%c",out_c);
                break;
            
            default:
            
                    putchar('%');
                    putchar(fmt[i]);

                break;
            }
        }
        else
        putchar(fmt[i]);
    }

    


}

int main(int argc, char *argv[])
{   
    my_printf("im %d tall\n", 27);
    my_printf("test character %c\n",'dd');
    my_printf("test string is %s\n","stringg");
    my_printf("test string is %f\n","nothing");
    return 0;
}