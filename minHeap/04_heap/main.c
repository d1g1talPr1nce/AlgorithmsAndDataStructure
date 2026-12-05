#include "heap.h"
#include "mymalloc.h"
#include "test.h"

#include <stdio.h>
#include <string.h>

static Data_t P(const char *name)
{
  Data_t d = {0};
  strncpy(d.name, name, sizeof(d.name) - 1);
  d.age = (double)strlen(name);
  return d;
}

/* platí vlastnost min-haldy? rodič <= potomek pro každý prvek */
static bool is_heap(const tHeap *h)
{
  for (size_t i = 1; i < h->count; i++)
    if (Data_Cmp(&h->array[(i - 1) / 2], &h->array[i]) > 0) return false;
  return true;
}

static void print_node(size_t i, const Data_t *d) { printf("[%zu]%s ", i, d->name); }
static void print(const tHeap *h)
{
  printf("     pole: ");
  Heap_Process(*h, print_node);
  printf("  count=%zu maxItems=%zu\n", h->count, h->maxItems);
}

static int cb_calls = 0;
static void count_cb(size_t i, const Data_t *d) { (void)i; (void)d; cb_calls++; }

int main(void)
{
  tHeap h;
  Data_t d;

  TEST_SECTION("0 Init (hotove)");
  CHECK(Heap_Init(&h));
  CHECK(h.count == 0 && h.maxItems == MAX_ITEMS_START);
  CHECK(Heap_Empty(h));
  CHECK(!Heap_FindMin(h, &d));

  TEST_SECTION("1 Insert - bez probublavani");
  CHECK(Heap_Insert(&h, P("Adam")));
  CHECK(h.count == 1 && strcmp(h.array[0].name, "Adam") == 0);
  CHECK(Heap_Insert(&h, P("Eva")));
  CHECK(Heap_Insert(&h, P("Jan")));
  CHECK(h.count == 3 && is_heap(&h));
  CHECK(strcmp(h.array[0].name, "Adam") == 0);
  print(&h);

  TEST_SECTION("1 Insert - probublani az do korene");
  CHECK(Heap_Insert(&h, P("Aa")));                  /* nove minimum */
  CHECK(strcmp(h.array[0].name, "Aa") == 0);
  CHECK(strcmp(h.array[1].name, "Adam") == 0);      /* Adam spadl o patro */
  CHECK(strcmp(h.array[3].name, "Eva") == 0);       /* Eva az do listu */
  CHECK(is_heap(&h));
  CHECK(h.maxItems == 4);
  print(&h);

  TEST_SECTION("1 Insert - realokace (x2)");
  CHECK(Heap_Insert(&h, P("Petr")));                /* 5. prvek -> 8 */
  CHECK(h.count == 5 && h.maxItems == 8);
  CHECK(is_heap(&h));
  CHECK(Heap_Insert(&h, P("Bara")));
  CHECK(Heap_Insert(&h, P("Ota")));
  CHECK(Heap_Insert(&h, P("Ivo")));
  CHECK(h.count == 8 && h.maxItems == 8);
  CHECK(Heap_Insert(&h, P("A")));                   /* 9. prvek -> 16, nove minimum */
  CHECK(h.count == 9 && h.maxItems == 16);
  CHECK(strcmp(h.array[0].name, "A") == 0);
  CHECK(is_heap(&h));
  CHECK(h.array[0].age == 1.0);                     /* presunula se cela struktura */
  CHECK(myAllocLive() == 1);                        /* realloc nenechal stare pole */
  print(&h);

  TEST_SECTION("1 Insert - NULL a duplicity");
  CHECK(!Heap_Insert(NULL, P("X")));
  CHECK(Heap_Insert(&h, P("Eva")));                 /* duplicita je povolena */
  CHECK(h.count == 10 && is_heap(&h));
  CHECK(Heap_FindMin(h, &d) && strcmp(d.name, "A") == 0);
  print(&h);

  TEST_SECTION("2 DeleteMin - vraci prvky serazene");
  const char *expected[] = {"A", "Aa", "Adam", "Bara", "Eva", "Eva", "Ivo", "Jan", "Ota", "Petr"};
  bool order_ok = true, heap_ok = true;
  for (int i = 0; i < 10; i++) {
    Data_t out = {0};
    if (!Heap_DeleteMin(&h, &out) || strcmp(out.name, expected[i]) != 0) {
      order_ok = false;
      printf("     %d. DeleteMin: cekam %s, dostal jsem %s\n", i + 1, expected[i], out.name);
    }
    if (!is_heap(&h)) heap_ok = false;
    if (h.count != (size_t)(9 - i)) heap_ok = false;
  }
  CHECK(order_ok);
  CHECK(heap_ok);
  CHECK(h.count == 0 && Heap_Empty(h));
  CHECK(h.maxItems == 16);                          /* pole se nezmensuje */

  TEST_SECTION("2 DeleteMin - okrajove pripady");
  CHECK(!Heap_DeleteMin(&h, &d));                   /* prazdna */
  CHECK(!Heap_DeleteMin(NULL, &d));
  CHECK(Heap_Insert(&h, P("Kuba")));
  CHECK(Heap_DeleteMin(&h, NULL));                  /* deletedValue muze byt NULL */
  CHECK(h.count == 0);

  /* uzel, ktery ma jen LEVEHO potomka: po smazani zbyde [B, C]  */
  CHECK(Heap_Insert(&h, P("A")));
  CHECK(Heap_Insert(&h, P("C")));
  CHECK(Heap_Insert(&h, P("B")));
  CHECK(Heap_DeleteMin(&h, &d) && strcmp(d.name, "A") == 0);
  CHECK(h.count == 2 && strcmp(h.array[0].name, "B") == 0 && is_heap(&h));
  /* korenu se 2 potomky: musi jit na MENSIHO */
  CHECK(Heap_Insert(&h, P("Z")));
  CHECK(Heap_Insert(&h, P("D")));                   /* pole: B C Z D */
  CHECK(Heap_DeleteMin(&h, &d) && strcmp(d.name, "B") == 0);
  CHECK(strcmp(h.array[0].name, "C") == 0 && is_heap(&h));
  print(&h);

  TEST_SECTION("Process (hotove)");
  cb_calls = 0;
  Heap_Process(h, count_cb);
  CHECK(cb_calls == (int)h.count);

  TEST_SECTION("Velky test: 1000 prvku");
  Heap_Destruct(&h);
  CHECK(Heap_Init(&h));
  char name[16];
  for (int i = 0; i < 1000; i++) {
    snprintf(name, sizeof(name), "n%04d", (i * 7919) % 1000);   /* zamichane poradi */
    if (!Heap_Insert(&h, P(name))) break;
  }
  CHECK(h.count == 1000 && is_heap(&h));
  bool sorted = true;
  Data_t prev = {0};
  for (int i = 0; i < 1000; i++) {
    if (!Heap_DeleteMin(&h, &d)) { sorted = false; break; }
    if (i > 0 && Data_Cmp(&prev, &d) > 0) sorted = false;
    prev = d;
  }
  CHECK(sorted);                                    /* = heapsort */
  CHECK(Heap_Empty(h));

  TEST_SECTION("Destruct + pamet");
  Heap_Destruct(&h);
  CHECK(h.array == NULL && h.count == 0 && h.maxItems == 0);
  Heap_Destruct(&h);
  Heap_Destruct(NULL);
  CHECK(myAllocLive() == 0);

  return TEST_SUMMARY();
}
