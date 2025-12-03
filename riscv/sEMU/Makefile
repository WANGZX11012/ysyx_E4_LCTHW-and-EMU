# 编译器
CC = gcc
# 编译选项
CFLAGS = -g -Wall

# 目标文件
TARGET = main

# 源文件
SRCS = main.c emu.c

# 规则
$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

# 清理
clean:
	rm -f $(TARGET)
