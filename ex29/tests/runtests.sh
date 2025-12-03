#!/bin/sh

echo "== Running unit tests =="

# 运行测试程序并传入参数
./tests/ex29 build/libex29.so print_a_message "Hello World"
./tests/ex29 build/libex29.so uppercase "Hello World"
./tests/ex29 build/libex29.so lowercase "Hello World"

echo "All tests done!"
