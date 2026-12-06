CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -I../common -I.
SRC     = hash.c data.c ../common/mymalloc.c

test: main.c $(SRC) hash.h data.h
	$(CC) $(CFLAGS) main.c $(SRC) -o test
	./test

clean:
	rm -f test
