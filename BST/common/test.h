/*! Minimalistický testovací rámec. */
#ifndef TEST_H
#define TEST_H
#include <stdio.h>

static int test_pass = 0, test_fail = 0;

#define CHECK(cond)                                                        \
  do {                                                                     \
    if (cond) { test_pass++; }                                             \
    else { test_fail++;                                                    \
           printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); }      \
  } while (0)

#define TEST_SECTION(name) printf("== %s\n", name)

#define TEST_SUMMARY()                                                     \
  (printf("\nVysledek: %d OK, %d FAIL\n", test_pass, test_fail),          \
   test_fail == 0 ? 0 : 1)
#endif
