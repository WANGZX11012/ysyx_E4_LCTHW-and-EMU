CC=cc
CFLAGS=-g -O2 -Wall -Wextra -Isrc -Iinclude -rdynamic -DNDEBUG
LIBS=-ldl

TARGET=tests/ex29_tests
LIB_SRC=src/libex29.c
LIB_OBJ=build/libex29.o
LIB_SO=build/libex29.so

all: $(LIB_SO) $(TARGET)

# 编译共享库
$(LIB_OBJ): $(LIB_SRC)
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

$(LIB_SO): $(LIB_OBJ)
	$(CC) -shared -o $@ $^ $(LIBS)

# 编译测试程序
$(TARGET): tests/ex29_tests.c $(LIB_SO)
	$(CC) $(CFLAGS) $< -o $@ $(LIBS)

clean:
	rm -rf build $(TARGET) $(LIB_OBJ) $(LIB_SO)
