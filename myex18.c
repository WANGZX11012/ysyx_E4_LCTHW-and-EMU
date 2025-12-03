#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>


void die (const char *message)
{
    if(errno)
    perror(message);   //use perror
    else
    printf("ERR: %s\n",message);

    exit(1);
}

typedef int(*compare_cb)(int a, int b);

int *sort (int *numbers, int count , compare_cb cmp,const char *name)
{
    int tmp;
    int i;
    int j;

    int *target = malloc(sizeof(int) * count);
    if(!target) die("MEM ERR");
    memcpy(target, numbers, count*sizeof(int));

    printf("Using %s to sort:",name);

    for(i = 0; i < count ; i++)
    {  //count 
        for ( j = 0; j < count - 1; j++)
        {
            if (cmp(target[j],target[j+1]) > 0)
            {
                tmp = target[j+1];
                target[j+1] = target [j];
                target[j] = tmp;
            }
            
        }
    }     
        return target;
}

int sorted_order(int a, int b)
{
    return (a - b);
}

int reverse_order(int a, int b)
{
    return (b - a);
}

int strange_order(int a, int b)
{
    if(a == 0 || b == 0) {
        return 0;
    } else {
        return a % b;
    }
}


void test_sorting (int *number, int count, compare_cb cmp, const char *name)
{
    int *sorted = sort(number, count, cmp, name); //release
    if(!sorted) die("sort error\n");
    
    for(int i = 0; i < count; i++ )
    {
        printf(" %d ",sorted[i]);
    }
    printf("\n");

    free(sorted);
}


int main(int argc, char *argv[])
{
    if(argc < 2) die("USAGE_EXAMPLE: myex18 4 3 1 5 6");
    int count = argc - 1;
    char **source_num = argv + 1; 
    int *numbers = malloc(sizeof(int) * count);   //malloc must be free
    for (int i = 0; i < count; i++)
    {
        numbers[i] = atoi(source_num[i]);
    }
    


    test_sorting(numbers,count,sorted_order,"sorted_order");

    free(numbers);

    return 0;
}



