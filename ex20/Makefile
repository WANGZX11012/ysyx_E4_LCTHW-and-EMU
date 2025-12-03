CC = gcc
CFLAGS = -Wall -g  -D NDEBUG

TARGET = test20

$(TARGET): test20.c dbg.h
	$(CC) $(CFLAGS) test20.c -o $(TARGET)

clean:
	rm -f $(TARGET)