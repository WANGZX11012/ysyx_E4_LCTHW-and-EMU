# Makefile for ex19 project

CC = gcc
CFLAGS = -Wall -g

# 目标文件
OBJS = ex19.o object.o
BIN = ex19
TEST_SCRIPT = test_game.sh

# 默认目标
$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)

# 单独编译源文件为目标文件
ex19.o: ex19.c ex19.h object.h
	$(CC) $(CFLAGS) -c ex19.c

object.o: object.c object.h
	$(CC) $(CFLAGS) -c object.c

# 测试目标
test: $(BIN) $(TEST_SCRIPT)
	chmod +x $(TEST_SCRIPT)
	./$(TEST_SCRIPT)

# 清理编译生成的文件
clean:
	rm -f $(OBJS) $(BIN) output*.txt
