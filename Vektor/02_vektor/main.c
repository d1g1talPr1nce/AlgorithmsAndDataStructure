#include "vector.h"
#include "mymalloc.h"
#include "test.h"

/* porovná obsah vektoru s očekávaným polem */
static bool same(const tVector *v, const tData *exp, size_t n) {
  if (v->count != n) return false;
  for (size_t i = 0; i < n; i++) if (v->items[i] != exp[i]) return false;
  return true;
}
#define SAME(v, ...) same(&(v), (tData[]){__VA_ARGS__}, sizeof((tData[]){__VA_ARGS__}) / sizeof(tData))

static void print(const tVector *v) {
  printf("     vektor: [");
  for (size_t i = 0; i < v->count; i++) printf(i ? ", %d" : "%d", v->items[i]);
  printf("]  count=%zu capacity=%zu\n", v->count, v->capacity);
}

int main(void) {
  tVector v;

  TEST_SECTION("Append");
  CHECK(Vector_Init(&v));
  CHECK(Vector_Append(&v, 10));
  CHECK(Vector_Append(&v, 20));
  CHECK(Vector_Append(&v, 30));
  CHECK(SAME(v, 10, 20, 30));
  CHECK(v.capacity == 4);
  CHECK(Vector_Append(&v, 40));
  CHECK(v.capacity == 4);                 /* ještě se vejde */
  CHECK(Vector_Append(&v, 50));           /* tady musí proběhnout realloc */
  CHECK(v.capacity == 8);
  CHECK(SAME(v, 10, 20, 30, 40, 50));
  for (int i = 0; i < 100; i++) CHECK(Vector_Append(&v, i));
  CHECK(v.count == 105);
  CHECK(v.capacity == 128);
  CHECK(v.items[104] == 99);
  CHECK(!Vector_Append(NULL, 1));
  print(&v);
  Vector_Destruct(&v);

  TEST_SECTION("InsertAt");
  CHECK(Vector_Init(&v));
  CHECK(Vector_InsertAt(&v, 0, 30));      /* [30]           */
  CHECK(Vector_InsertAt(&v, 0, 10));      /* [10,30]        na začátek */
  CHECK(Vector_InsertAt(&v, 1, 20));      /* [10,20,30]     doprostřed */
  CHECK(Vector_InsertAt(&v, 3, 40));      /* [10,20,30,40]  na konec   */
  CHECK(SAME(v, 10, 20, 30, 40));
  CHECK(Vector_InsertAt(&v, 2, 99));      /* plno -> realloc */
  CHECK(SAME(v, 10, 20, 99, 30, 40));
  CHECK(v.capacity == 8);
  CHECK(!Vector_InsertAt(&v, 6, 1));      /* index > count */
  CHECK(SAME(v, 10, 20, 99, 30, 40));     /* nic se nezměnilo */
  CHECK(!Vector_InsertAt(NULL, 0, 1));
  print(&v);
  Vector_Destruct(&v);

  TEST_SECTION("RemoveAt");
  tData r = -1;
  CHECK(Vector_Init(&v));
  for (int i = 1; i <= 5; i++) Vector_Append(&v, i * 10);   /* [10..50] */
  CHECK(Vector_RemoveAt(&v, 0, &r));      /* ze začátku */
  CHECK(r == 10);
  CHECK(SAME(v, 20, 30, 40, 50));
  CHECK(Vector_RemoveAt(&v, 3, &r));      /* z konce */
  CHECK(r == 50);
  CHECK(SAME(v, 20, 30, 40));
  CHECK(Vector_RemoveAt(&v, 1, NULL));    /* removed smí být NULL */
  CHECK(SAME(v, 20, 40));
  CHECK(!Vector_RemoveAt(&v, 2, &r));     /* index == count */
  CHECK(Vector_RemoveAt(&v, 0, &r));
  CHECK(Vector_RemoveAt(&v, 0, &r));
  CHECK(r == 40);
  CHECK(v.count == 0);
  CHECK(!Vector_RemoveAt(&v, 0, &r));     /* prázdný */
  CHECK(!Vector_RemoveAt(NULL, 0, &r));
  print(&v);
  Vector_Destruct(&v);

  TEST_SECTION("Pamet");
  CHECK(myAllocLive() == 0);              /* nic neuniklo */

  return TEST_SUMMARY();
}
