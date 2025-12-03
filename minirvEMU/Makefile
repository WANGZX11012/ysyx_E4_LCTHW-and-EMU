# 编译器
CC = gcc
# 编译选项
CFLAGS = -Wall -O2

# 源文件目录和目标目录
SRC_DIR = src
BUILD_DIR = build

# 源文件
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/mini.c
# 目标文件（.o）
OBJS = $(SRCS:.c=.o)

# 可执行文件名
TARGET = $(BUILD_DIR)/minirvemu

# 默认目标
all: $(TARGET)

# 链接生成可执行文件
$(TARGET): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# 编译每个 .c 文件成 .o 文件
$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# 清理
clean:
	rm -f $(SRC_DIR)/*.o
	rm -f $(TARGET)
