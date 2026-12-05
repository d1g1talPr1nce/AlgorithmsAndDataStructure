CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -I../common
SRC     = main.c heap.c data.c ../common/mymalloc.c

test: $(SRC) heap.h data.h
	$(CC) $(CFLAGS) $(SRC) -o test
	./test

clean:
	rm -f test
