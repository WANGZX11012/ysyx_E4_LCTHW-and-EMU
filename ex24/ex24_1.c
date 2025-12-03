#include <stdio.h>
#include "dbg.h"
#include <stdlib.h>
#include <ctype.h>
#define MAX_DATA 100

typedef enum EyeColor {
    BLUE_EYES, GREEN_EYES, BROWN_EYES,
    BLACK_EYES, OTHER_EYES
} EyeColor;

const char *EYE_COLOR_NAMES[] = {
    "Blue", "Green", "Brown", "Black", "Other"
};

typedef struct Person {
    int age;
    char first_name[MAX_DATA];
    char last_name[MAX_DATA];
    EyeColor eyes;

    char eyestring[MAX_DATA];

    float income;
} Person;

void clean(char *input)
{
    size_t len = strlen(input);
    if(len > 0 && input[len-1] == '\n')
    {
        input[len-1] = '\0';
    }

    char cleaned[MAX_DATA];
    int j = 0;
    for(int i = 0; i < strlen(input); i++)
    {
        if(!isspace((unsigned char) input[i]))
        {
            cleaned[j++] = input[i];
        }
    }

    strcpy(input,cleaned);

}

int main(int argc, char *argv[])
{
    Person you = {.age = 0};
    int i = 0;
    char *in = NULL;

    printf("What's your First Name? ");
    in = fgets(you.first_name, MAX_DATA-1, stdin); //stdin -> keyboard input
    check(in != NULL, "Failed to read first name.");
    clean(you.first_name);

    printf("What's your Last Name? ");
    in = fgets(you.last_name, MAX_DATA-1, stdin);
    check(in != NULL, "Failed to read last name.");
    clean(you.last_name);

    printf("How old are you? ");
    int rc = scanf("%d", &you.age);
    check(rc > 0, "You have to enter a number.");

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);  //清理缓冲区的换行符

    printf("What color are your eyes:\n");
    for(i = 0; i <= OTHER_EYES; i++) {
        printf("%d) %s\n", i+1, EYE_COLOR_NAMES[i]);
    }
    printf("> ");
    
    char *your = fgets(you.eyestring, MAX_DATA-1, stdin);
    size_t len = strlen(your);
    if (len > 0 && your[len-1] == '\n') 
    {
    your[len-1] = '\0';
    }
    check (atoi(your) > 0, "You have to enter a number.");

    you.eyes = atoi(your) - 1;
    check(you.eyes <= OTHER_EYES && you.eyes >= 0, "Do it right, that's not an option.");

    printf("How much do you make an hour? ");
    rc = scanf("%f", &you.income);
    check(rc > 0, "Enter a floating point number.");

    printf("----- RESULTS -----\n");

    printf("First Name: %s ", you.first_name);
    printf(" Last Name: %s", you.last_name);
    printf("Age: %d\n", you.age);
    printf("Eyes: %s\n", EYE_COLOR_NAMES[you.eyes]);
    printf("Income: %.2f\n", you.income);

    return 0;
error:

    return -1;
}