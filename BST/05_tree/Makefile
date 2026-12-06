CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -I../common -I.
SRC     = tree.c data.c ../common/mymalloc.c

test: main.c $(SRC) include/tree.h data.h
	$(CC) $(CFLAGS) main.c $(SRC) -o test
	./test

extra: main_extra.c tree_extra.c tree_extra.h $(SRC) include/tree.h data.h
	$(CC) $(CFLAGS) main_extra.c tree_extra.c $(SRC) -o test_extra
	./test_extra

clean:
	rm -f test test_extra
