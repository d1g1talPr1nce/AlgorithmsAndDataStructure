#include "list_extra.h"
#include "mymalloc.h"
#include "test.h"

static bool same(const tList *l, const tData *exp, size_t n) {
  if (l->count != n) return false;
  const tNode *a = l->head;
  for (size_t i = 0; i < n; i++, a = a->next)
    if (a == NULL || a->data != exp[i]) return false;
  return a == NULL;
}
#define SAME(l, ...) same(&(l), (tData[]){__VA_ARGS__}, sizeof((tData[]){__VA_ARGS__}) / sizeof(tData))
#define EMPTY(l) ((l).head == NULL && (l).count == 0)

static void print(const tList *l) {
  printf("     seznam: ");
  for (const tNode *a = l->head; a; a = a->next) printf("[%d] -> ", a->data);
  printf("NULL   count=%zu\n", l->count);
}

static void build(tList *l, const tData *v, size_t n) {
  List_Init(l);
  for (size_t i = 0; i < n; i++) List_InsertLast(l, v[i]);
}
#define BUILD(l, ...) build(&(l), (tData[]){__VA_ARGS__}, sizeof((tData[]){__VA_ARGS__}) / sizeof(tData))

int main(void) {
  setvbuf(stdout, NULL, _IONBF, 0);
  tList l;

  TEST_SECTION("1 InsertSorted");
  List_Init(&l);
  CHECK(List_InsertSorted(&l, 5));          /* do prázdného */
  CHECK(SAME(l, 5));
  CHECK(List_InsertSorted(&l, 1));          /* nový head */
  CHECK(SAME(l, 1, 5));
  CHECK(List_InsertSorted(&l, 9));          /* na konec */
  CHECK(SAME(l, 1, 5, 9));
  CHECK(List_InsertSorted(&l, 3));          /* doprostřed */
  CHECK(List_InsertSorted(&l, 7));
  CHECK(SAME(l, 1, 3, 5, 7, 9));
  CHECK(List_InsertSorted(&l, 5));          /* duplicita */
  CHECK(SAME(l, 1, 3, 5, 5, 7, 9));
  CHECK(List_InsertSorted(&l, 0));
  CHECK(SAME(l, 0, 1, 3, 5, 5, 7, 9));
  CHECK(!List_InsertSorted(NULL, 1));
  CHECK(myAllocLive() == 7);
  print(&l);
  List_Destruct(&l);

  TEST_SECTION("2 RemoveAll");
  BUILD(l, 7, 1, 7, 7, 2, 7);
  CHECK(List_RemoveAll(&l, 7) == 4);        /* head, uprostřed 2x za sebou, konec */
  CHECK(SAME(l, 1, 2));
  CHECK(myAllocLive() == 2);                /* smazané uzly jsou uvolněné */
  CHECK(List_RemoveAll(&l, 99) == 0);
  CHECK(SAME(l, 1, 2));
  print(&l);
  List_Destruct(&l);
  BUILD(l, 4, 4, 4);
  CHECK(List_RemoveAll(&l, 4) == 3);        /* všechno */
  CHECK(EMPTY(l));
  CHECK(List_RemoveAll(&l, 4) == 0);        /* prázdný */
  CHECK(List_RemoveAll(NULL, 4) == 0);
  CHECK(myAllocLive() == 0);

  TEST_SECTION("3 Reverse");
  BUILD(l, 1, 2, 3, 4);
  tNode *prvni = l.head;
  List_Reverse(&l);
  CHECK(SAME(l, 4, 3, 2, 1));
  CHECK(prvni->next == NULL);               /* bývalý head je teď poslední */
  CHECK(myAllocLive() == 4);                /* žádný malloc/free navíc */
  List_Reverse(&l);
  CHECK(SAME(l, 1, 2, 3, 4));
  CHECK(l.head == prvni);                   /* stejné uzly, jen přepojené */
  print(&l);
  List_Destruct(&l);
  BUILD(l, 42);
  List_Reverse(&l);
  CHECK(SAME(l, 42));
  List_Destruct(&l);
  List_Init(&l);
  List_Reverse(&l);
  CHECK(EMPTY(l));
  List_Reverse(NULL);
  CHECK(1);

  TEST_SECTION("Pamet");
  CHECK(myAllocLive() == 0);
  return TEST_SUMMARY();
}
