CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

all: kvstore

kvstore: main.c kvstore.c kvstore.h
	$(CC) $(CFLAGS) main.c kvstore.c -o kvstore

clean:
	rm -f kvstore
