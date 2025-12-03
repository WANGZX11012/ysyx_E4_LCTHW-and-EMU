#include <stdio.h>

// 定义一个结构体，里面有一个函数指针成员
typedef struct {
    int (*init)(void *self);   // 函数指针：接受 void* 参数，返回 int
} Object;

// 定义一个函数，签名和函数指针匹配
int my_init(void *self) {
    printf("my_init called! self = %p\n", self);
    return 42;  // 返回一个整数
}

int main() {
    Object obj;          // 创建结构体对象
    obj.init = my_init;  // 把函数指针指向 my_init

    // 调用函数指针，相当于调用 my_init(&obj)
    int result = obj.init(&obj);   //只要调用了它，就一定会打印。

    printf("Result = %d\n", result);
    return 0;
}
