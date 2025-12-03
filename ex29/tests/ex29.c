#include <stdio.h>
#include "dbg.h"
#include <dlfcn.h>
#include <stdlib.h>

typedef int (*lib_function)(const char *data);
typedef int (*lib_function1)(const char *data, size_t len);


int main(int argc, char *argv[])
{
    int rc = 0;
    check(argc == 5 || argc == 4, "USAGE: ex29 libex29.so function data"); //4 or 5 parameter

    char *lib_file = argv[1];
    char *func_to_run = argv[2];
    char *data = argv[3];
    size_t len = 0;

    
    
    void *lib = dlopen(lib_file, RTLD_NOW);
    check(lib != NULL, "Failed to open the library %s: %s", lib_file, dlerror());

    if((strcmp(func_to_run, "uppercase") == 0 || strcmp(func_to_run, "lowercase") == 0)) //needs more parameter
    {
        len = strlen(argv[3]);
        lib_function1 func = (lib_function1)dlsym(lib, func_to_run);
        check(func != NULL, "Did not find %s function in the library %s: %s", func_to_run, lib_file, dlerror());
        rc = func(data,len);
    } 
    
    else 
    {
        lib_function func = (lib_function)dlsym(lib, func_to_run);
        check(func != NULL, "Did not find %s function in the library %s: %s", func_to_run, lib_file, dlerror());
        rc = func(data);
    }

    check(rc == 0, "Function %s return %d for data: %s", func_to_run, rc, data);

    rc = dlclose(lib);
    check(rc == 0, "Failed to close %s", lib_file);

    return 0;

error:
    return 1;
}