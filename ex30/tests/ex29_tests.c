#include "minunit.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 函数指针类型要和 libex29.c 中的函数定义保持一致
typedef int (*print_a_message_t)(const char *);
typedef int (*case_func_t)(const char *, size_t);
typedef int (*fail_func_t)(const char *);

static void *lib = NULL;
static print_a_message_t print_a_message;
static case_func_t uppercase;
static case_func_t lowercase;
static fail_func_t fail_on_purpose;

// 初始化动态库和函数指针
static void load_library() {
    lib = dlopen("../build/libex29.so", RTLD_NOW);
    if(!lib) {
        fprintf(stderr, "dlopen failed: %s\n", dlerror());
        exit(1);
    }

    dlerror(); // 清空旧错误
    print_a_message = (print_a_message_t)dlsym(lib, "print_a_message");
    uppercase       = (case_func_t)dlsym(lib, "uppercase");
    lowercase       = (case_func_t)dlsym(lib, "lowercase");
    fail_on_purpose = (fail_func_t)dlsym(lib, "fail_on_purpose");

    char *err = dlerror();
    if(err) {
        fprintf(stderr, "dlsym failed: %s\n", err);
        exit(1);
    }
}

// 单元测试函数
char *test_print_a_message() {
    int rc = print_a_message("Hello World");
    mu_assert(rc == 0, "print_a_message failed");
    return NULL;
}

char *test_uppercase() {
    int rc = uppercase("Hello World", strlen("Hello World"));
    mu_assert(rc == 0, "uppercase failed");
    return NULL;
}

char *test_lowercase() {
    int rc = lowercase("Hello World", strlen("Hello World"));
    mu_assert(rc == 0, "lowercase failed");
    return NULL;
}

char *test_fail_on_purpose() {
    int rc = fail_on_purpose("Hello World");
    mu_assert(rc == 1, "fail_on_purpose should return 1");
    return NULL;
}

// 运行所有测试
char *all_tests() {
    mu_suite_start();
    load_library();   // 在运行测试前加载库
    mu_run_test(test_print_a_message);
    mu_run_test(test_uppercase);
    mu_run_test(test_lowercase);
    mu_run_test(test_fail_on_purpose);
    dlclose(lib);
    return NULL;
}

RUN_TESTS(all_tests);
