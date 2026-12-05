CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -I../common
SRC     = heap.c data.c ../common/mymalloc.c

test: main.c $(SRC) heap.h data.h
	$(CC) $(CFLAGS) main.c $(SRC) -o test
	./test

extra: main_extra.c heap_extra.c heap_extra.h $(SRC) heap.h data.h
	$(CC) $(CFLAGS) main_extra.c heap_extra.c $(SRC) -o test_extra
	./test_extra

clean:
	rm -f test test_extra
