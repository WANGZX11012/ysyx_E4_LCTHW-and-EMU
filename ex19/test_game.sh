#!/bin/bash

# 编译游戏
make

# 测试用例 1：进入房间并退出
echo -e "q\n" | ./ex19 > output1.txt

