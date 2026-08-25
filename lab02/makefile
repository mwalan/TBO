CC = gcc
CFLAGS = -Wall -O3
LDFLAGS = -lm

all: main

main: main.c bst.c stack.c queue.c
	$(CC) $(CFLAGS) main.c bst.c stack.c queue.c -o main $(LDFLAGS)

clean:
	rm -f main