# 指定编译器和编译选项
CC = gcc
CFLAGS = -Wall -g -DNDEBUG

# 目标文件
TARGET = ex22_main
OBJS = ex22.o ex22_main.o

# 默认目标：编译并链接
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# 编译 ex22.c -> ex22.o
ex22.o: ex22.c ex22.h
	$(CC) $(CFLAGS) -c ex22.c -o ex22.o

# 编译 ex22_main.c -> ex22_main.o
ex22_main.o: ex22_main.c ex22.h
	$(CC) $(CFLAGS) -c ex22_main.c -o ex22_main.o

# 清理生成的文件
clean:
	rm -f $(OBJS) $(TARGET)
