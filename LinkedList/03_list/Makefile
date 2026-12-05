CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -I../common

test: main.c list.c list.h
	$(CC) $(CFLAGS) main.c list.c ../common/mymalloc.c -o test
	./test

extra: main_extra.c list_extra.c list_extra.h list.c list.h
	$(CC) $(CFLAGS) main_extra.c list_extra.c list.c ../common/mymalloc.c -o test_extra
	./test_extra

clean:
	rm -f test test_extra
