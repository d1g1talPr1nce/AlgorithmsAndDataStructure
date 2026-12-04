#include <time.h>
#include "vector_extra.h"
#include "mymalloc.h"
#include "test.h"

static bool same(const tVector *v, const tData *exp, size_t n) {
  if (v->count != n) return false;
  for (size_t i = 0; i < n; i++) if (v->items[i] != exp[i]) return false;
  return true;
}
#define SAME(v, ...) same(&(v), (tData[]){__VA_ARGS__}, sizeof((tData[]){__VA_ARGS__}) / sizeof(tData))

static void fill(tVector *v, const tData *a, size_t n) {
  Vector_Init(v);
  for (size_t i = 0; i < n; i++) Vector_Append(v, a[i]);
}
#define FILL(v, ...) fill(&(v), (tData[]){__VA_ARGS__}, sizeof((tData[]){__VA_ARGS__}) / sizeof(tData))

int main(void) {
  tVector v, w;
  size_t idx;

  TEST_SECTION("1 IndexOf");
  FILL(v, 10, 20, 30, 20);
  idx = 99;
  CHECK( Vector_IndexOf(&v, 10, &idx) && idx == 0);
  CHECK( Vector_IndexOf(&v, 20, &idx) && idx == 1);   /* první výskyt */
  CHECK( Vector_IndexOf(&v, 30, &idx) && idx == 2);
  idx = 99;
  CHECK(!Vector_IndexOf(&v, 77, &idx) && idx == 99);  /* nenalezeno, idx nezměněn */
  CHECK(!Vector_IndexOf(NULL, 10, &idx));
  CHECK(!Vector_IndexOf(&v, 10, NULL));
  Vector_Destruct(&v);
  Vector_Init(&v);
  CHECK(!Vector_IndexOf(&v, 10, &idx));               /* prázdný */
  Vector_Destruct(&v);

  TEST_SECTION("2 Reverse");
  FILL(v, 1, 2, 3, 4, 5);  Vector_Reverse(&v);  CHECK(SAME(v, 5, 4, 3, 2, 1));  Vector_Destruct(&v);
  FILL(v, 1, 2, 3, 4);     Vector_Reverse(&v);  CHECK(SAME(v, 4, 3, 2, 1));     Vector_Destruct(&v);
  FILL(v, 7);              Vector_Reverse(&v);  CHECK(SAME(v, 7));              Vector_Destruct(&v);
  Vector_Init(&v);         Vector_Reverse(&v);  CHECK(v.count == 0);            Vector_Destruct(&v);
  Vector_Reverse(NULL);    CHECK(1);            /* nespadlo */

  TEST_SECTION("3 Clone");
  FILL(v, 1, 2, 3, 4, 5);                       /* capacity 8 */
  CHECK(Vector_Clone(&w, &v));
  CHECK(SAME(w, 1, 2, 3, 4, 5));
  CHECK(w.capacity == v.capacity);
  CHECK(w.items != v.items);                    /* VLASTNÍ pole */
  w.items[0] = 99;
  CHECK(v.items[0] == 1);                       /* změna kopie neovlivní originál */
  Vector_Append(&w, 6);
  CHECK(v.count == 5 && w.count == 6);
  Vector_Destruct(&w);
  CHECK(SAME(v, 1, 2, 3, 4, 5));                /* originál přežil zničení kopie */
  CHECK(!Vector_Clone(NULL, &v));
  CHECK(!Vector_Clone(&w, NULL));
  Vector_Destruct(&v);

  TEST_SECTION("4 Shrink");
  Vector_Init(&v);
  for (int i = 0; i < 16; i++) Vector_Append(&v, i);   /* count 16, cap 16 */
  CHECK(v.capacity == 16);
  CHECK(!Vector_Shrink(&v));                    /* 100 % */
  while (v.count > 4) Vector_RemoveAt(&v, 0, NULL);
  CHECK(!Vector_Shrink(&v) && v.capacity == 16);   /* přesně 25 % -> ne */
  Vector_RemoveAt(&v, 0, NULL);                 /* count 3 */
  CHECK( Vector_Shrink(&v) && v.capacity == 8); /* 3/16 < 25 % -> 8 */
  CHECK(SAME(v, 13, 14, 15));                   /* data zachována */
  CHECK(!Vector_Shrink(&v) && v.capacity == 8); /* 3/8 = 37 % -> ne */
  Vector_RemoveAt(&v, 0, NULL);                 /* count 2, 2/8 = 25 % */
  Vector_RemoveAt(&v, 0, NULL);                 /* count 1, 1/8 < 25 % */
  CHECK( Vector_Shrink(&v) && v.capacity == 4);
  Vector_RemoveAt(&v, 0, NULL);                 /* count 0 */
  CHECK(!Vector_Shrink(&v) && v.capacity == 4); /* pod START_CAPACITY ne */
  CHECK(Vector_Append(&v, 42) && SAME(v, 42));  /* vektor dál funguje */
  CHECK(!Vector_Shrink(NULL));
  Vector_Destruct(&v);

  TEST_SECTION("5 RemoveAll");
  FILL(v, 1, 2, 1, 3, 1);  CHECK(Vector_RemoveAll(&v, 1) == 3);  CHECK(SAME(v, 2, 3));        Vector_Destruct(&v);
  FILL(v, 1, 2, 3);        CHECK(Vector_RemoveAll(&v, 9) == 0);  CHECK(SAME(v, 1, 2, 3));     Vector_Destruct(&v);
  FILL(v, 5, 5, 5);        CHECK(Vector_RemoveAll(&v, 5) == 3);  CHECK(v.count == 0);         Vector_Destruct(&v);
  FILL(v, 4, 4, 1, 4, 2, 4); CHECK(Vector_RemoveAll(&v, 4) == 4); CHECK(SAME(v, 1, 2));       Vector_Destruct(&v);
  CHECK(Vector_RemoveAll(NULL, 1) == 0);

  /* rychlost: 100 000 prvků, každý druhý se maže */
  Vector_Init(&v);
  for (int i = 0; i < 100000; i++) Vector_Append(&v, i % 2);
  clock_t t0 = clock();
  size_t r = Vector_RemoveAll(&v, 0);
  double ms = 1000.0 * (double)(clock() - t0) / CLOCKS_PER_SEC;
  CHECK(r == 50000 && v.count == 50000 && v.items[0] == 1 && v.items[49999] == 1);
  printf("     RemoveAll na 100 000 prvcich: %.1f ms\n", ms);
  if (ms > 200) { test_fail++; printf("  FAIL: prilis pomale -> nejspis O(n^2), pozadovano O(n)\n"); }
  else test_pass++;
  Vector_Destruct(&v);

  TEST_SECTION("Pamet");
  CHECK(myAllocLive() == 0);

  return TEST_SUMMARY();
}
