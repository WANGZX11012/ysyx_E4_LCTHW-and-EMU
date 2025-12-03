#include <stdio.h>
#include <string.h>

struct Person
{
    char name[100];
    int age;
    int height;
    int weight;
};

struct Person Personcreat(const char *name, int age, int weight, int height)
{   
    struct Person who;
    strcpy(who.name,name);
    who.age = age;
    who.weight = weight;
    who.height = height;
    return who;
}

void Print_data(struct Person who)
{
    printf("name is %s\n",who.name);
    printf("age is %d\n",who.age);
    printf("weight is %d\n",who.weight);
    printf("height is %d\n",who.height);
}

int main()
{
    struct Person Joe = Personcreat("Joe",32,70,170);
    Print_data(Joe);
    return 0;
}

