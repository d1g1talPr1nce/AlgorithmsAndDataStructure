CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -I../common
SRC     = main.c list.c ../common/mymalloc.c

test: $(SRC) list.h
	$(CC) $(CFLAGS) $(SRC) -o test
	./test

clean:
	rm -f test
