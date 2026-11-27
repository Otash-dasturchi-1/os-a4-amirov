CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude -Isrc
TARGET = fd_analyzer
SRCS = src/main.c src/fd_utils.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

src/%.o: src/%.c src/fd_utils.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) fd_report.txt

.PHONY: all clean
