CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

all: programa

programa: main.c queue.c queue.h
	$(CC) $(CFLAGS) main.c queue.c -o programa

clean:
	rm -f programa
