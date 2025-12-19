CC     = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = circle
OBJS   = main.o perimeter.o area.o

$(TARGET): $(OBJS)
	$(CC) -o $@ $(OBJS)

main.o: main.c
perimeter.o: perimeter.c pi.h
area.o: area.c pi.h

.PHONY: clean
clean:
	rm -f $(OBJS) $(TARGET)
