#include <stdio.h>
#include <string.h>

struct Person {
    char name[100];  // 用字符数组代替 char*，避免 strdup 和 malloc
    int age;
    int height;
    int weight;
};

// 创建结构体（返回值传递）
struct Person Person_create(const char *name, int age, int height, int weight)
{
    struct Person who;
    strncpy(who.name, name, sizeof(who.name) - 1);
    who.name[sizeof(who.name) - 1] = '\0';  // 确保字符串结尾安全
    who.age = age;
    who.height = height;
    who.weight = weight;
    return who;
}

// 打印结构体（值传递）
void Person_print(struct Person who)
{
    printf("Name: %s\n", who.name);
    printf("\tAge: %d\n", who.age);
    printf("\tHeight: %d\n", who.height);
    printf("\tWeight: %d\n", who.weight);
}

int main()
{
    // 在栈上创建结构体变量
    struct Person joe = Person_create("Joe Alex", 32, 64, 140);
    struct Person frank = Person_create("Frank Blank", 20, 72, 180);

    // 打印结构体内容
    printf("Joe is at memory location %p:\n", (void*)&joe);
    Person_print(joe);

    printf("Frank is at memory location %p:\n", (void*)&frank);
    Person_print(frank);

    // 修改结构体成员
    joe.age += 20;
    joe.height -= 2;
    joe.weight += 40;
    Person_print(joe);

    frank.age += 20;
    frank.weight += 20;
    Person_print(frank);

    return 0;
}
