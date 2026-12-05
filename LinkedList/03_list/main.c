#include "list.h"
#include "mymalloc.h"
#include "test.h"

/* porovná seznam s očekávaným polem (i count) */
static bool same(const tList *l, const tData *exp, size_t n) {
  if (l->count != n) return false;
  const tNode *a = l->head;
  for (size_t i = 0; i < n; i++, a = a->next)
    if (a == NULL || a->data != exp[i]) return false;
  return a == NULL;
}
#define SAME(l, ...) same(&(l), (tData[]){__VA_ARGS__}, sizeof((tData[]){__VA_ARGS__}) / sizeof(tData))

static void print(const tList *l) {
  printf("     seznam: ");
  for (const tNode *a = l->head; a; a = a->next) printf("[%d] -> ", a->data);
  printf("NULL   count=%zu\n", l->count);
}

int main(void) {
  tList l;

  TEST_SECTION("1 InsertFirst");
  CHECK(List_Init(&l));
  CHECK(List_InsertFirst(&l, 3));
  CHECK(List_InsertFirst(&l, 2));
  CHECK(List_InsertFirst(&l, 1));
  CHECK(SAME(l, 1, 2, 3));
  CHECK(List_Count(&l) == 3);
  CHECK(!List_InsertFirst(NULL, 1));
  print(&l);

  TEST_SECTION("2 InsertLast");
  CHECK(List_InsertLast(&l, 4));
  CHECK(List_InsertLast(&l, 5));
  CHECK(SAME(l, 1, 2, 3, 4, 5));
  CHECK(!List_InsertLast(NULL, 1));
  print(&l);

  TEST_SECTION("3 Find");
  tNode *n = List_Find(&l, 3);
  CHECK(n != NULL && n->data == 3);
  CHECK(n != NULL && n->next != NULL && n->next->data == 4);
  CHECK(List_Find(&l, 1) == l.head);
  CHECK(List_Find(&l, 99) == NULL);
  CHECK(List_Find(NULL, 1) == NULL);

  TEST_SECTION("4 Remove");
  CHECK(List_Remove(&l, 3));            /* uprostřed */
  CHECK(SAME(l, 1, 2, 4, 5));
  CHECK(List_Remove(&l, 1));            /* head */
  CHECK(SAME(l, 2, 4, 5));
  CHECK(List_Remove(&l, 5));            /* poslední */
  CHECK(SAME(l, 2, 4));
  CHECK(!List_Remove(&l, 99));          /* není tam */
  CHECK(SAME(l, 2, 4));
  CHECK(!List_Remove(NULL, 2));
  CHECK(myAllocLive() == 2);            /* smazané uzly byly uvolněny */
  print(&l);

  TEST_SECTION("5 Destruct");
  List_Destruct(&l);
  CHECK(l.head == NULL && l.count == 0);
  CHECK(myAllocLive() == 0);
  List_Destruct(&l);                    /* podruhé – nesmí spadnout */
  List_Destruct(NULL);
  CHECK(1);

  TEST_SECTION("Prazdny seznam");
  List_Init(&l);
  CHECK(List_InsertLast(&l, 7));        /* InsertLast do prázdného */
  CHECK(SAME(l, 7));
  CHECK(List_Remove(&l, 7));            /* smazání jediného prvku */
  CHECK(l.head == NULL && l.count == 0);
  CHECK(!List_Remove(&l, 7));           /* z prázdného */
  CHECK(List_Find(&l, 7) == NULL);
  for (int i = 0; i < 1000; i++) List_InsertFirst(&l, i);
  List_Destruct(&l);

  TEST_SECTION("Pamet");
  CHECK(myAllocLive() == 0);

  return TEST_SUMMARY();
}
