CC = gcc
CFLAGS = -Wall -g

TARGET = myprintf
OBJS = myprintf.o

$(TARGET) : $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

myprintf.o: myprintf.c
	$(CC) $(CFLAGS) -c myprintf.c -o myprintf.o

clean:
	rm -f $(OBJS) 