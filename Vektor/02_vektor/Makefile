CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -I../common

test: main.c vector.c vector.h
	$(CC) $(CFLAGS) main.c vector.c ../common/mymalloc.c -o test
	./test

extra: main_extra.c vector_extra.c vector_extra.h vector.c vector.h
	$(CC) $(CFLAGS) main_extra.c vector_extra.c vector.c ../common/mymalloc.c -o test_extra
	./test_extra

clean:
	rm -f test test_extra
