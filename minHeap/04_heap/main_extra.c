#include "heap_extra.h"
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

static void print_node(size_t i, const Data_t *d) { printf("[%zu]%s ", i, d->name); }
static void print(const tHeap *h)
{
  printf("     pole: ");
  Heap_Process(*h, print_node);
  printf("  count=%zu maxItems=%zu\n", h->count, h->maxItems);
}

/* pole jmen -> pole Data_t */
static void fill(Data_t *arr, const char **names, size_t n)
{
  for (size_t i = 0; i < n; i++) arr[i] = P(names[i]);
}
static bool names_are(const Data_t *arr, const char **names, size_t n)
{
  for (size_t i = 0; i < n; i++)
    if (strcmp(arr[i].name, names[i]) != 0) return false;
  return true;
}

int main(void)
{
  setvbuf(stdout, NULL, _IONBF, 0);
  tHeap h;

  TEST_SECTION("1 IsValid");
  Data_t a[8];
  const char *ok[]  = {"A", "C", "B", "E", "D"};          /* platná */
  const char *bad1[] = {"B", "A", "C"};                    /* kořen > levý */
  const char *bad2[] = {"A", "B", "C", "D", "E", "F", "B"}; /* chyba až v posledním listu: C > B */
  tHeap fake;
  fake.array = a; fake.maxItems = 8;
  fill(a, ok, 5);   fake.count = 5; CHECK(Heap_IsValid(fake));
  fill(a, bad1, 3); fake.count = 3; CHECK(!Heap_IsValid(fake));
  fill(a, bad2, 7); fake.count = 7; CHECK(!Heap_IsValid(fake));
  fake.count = 6;                   CHECK(Heap_IsValid(fake));   /* bez posledního už platí */
  fake.count = 1;                   CHECK(Heap_IsValid(fake));
  fake.count = 0;                   CHECK(Heap_IsValid(fake));
  const char *sib[] = {"A", "D", "B"};                     /* sourozenci nemusí být seřazení */
  fill(a, sib, 3);  fake.count = 3; CHECK(Heap_IsValid(fake));

  TEST_SECTION("2 Sort");
  const char *in[]  = {"Petr", "Eva", "Adam", "Zuzana", "Eva", "Bara", "Jan"};
  const char *out[] = {"Adam", "Bara", "Eva", "Eva", "Jan", "Petr", "Zuzana"};
  Data_t s[7];
  fill(s, in, 7);
  CHECK(Heap_Sort(s, 7));
  CHECK(names_are(s, out, 7));
  CHECK(s[0].age == 4.0);                    /* přesouvají se celé struktury */
  CHECK(myAllocLive() == 0);                 /* pomocná halda je zrušená */
  for (int i = 0; i < 7; i++) printf("%s ", s[i].name);
  printf("\n");
  CHECK(Heap_Sort(s, 0));
  CHECK(!Heap_Sort(NULL, 3));
  /* 1000 prvků (bude potřeba realokace uvnitř haldy) */
  static Data_t big[1000];
  char name[16];
  for (int i = 0; i < 1000; i++) {
    snprintf(name, sizeof(name), "n%04d", (i * 7919) % 1000);
    big[i] = P(name);
  }
  CHECK(Heap_Sort(big, 1000));
  bool sorted = true;
  for (int i = 1; i < 1000; i++) if (Data_Cmp(&big[i - 1], &big[i]) > 0) sorted = false;
  CHECK(sorted);
  CHECK(myAllocLive() == 0);

  TEST_SECTION("3 Build (Floyd)");
  const char *b_in[]  = {"E", "D", "C", "B", "A"};
  const char *floyd[] = {"A", "B", "C", "E", "D"};  /* výsledek Floydovy metody */
  const char *ins[]   = {"A", "B", "D", "E", "C"};  /* takhle by to dopadlo s Insertem */
  Data_t b[5];
  fill(b, b_in, 5);
  CHECK(Heap_Init(&h));
  CHECK(Heap_Build(&h, b, 5));               /* 5 > 4 -> realokace na přesně 5 */
  CHECK(h.count == 5 && h.maxItems == 5);
  CHECK(Heap_IsValid(h));
  CHECK(names_are(h.array, floyd, 5));
  if (names_are(h.array, ins, 5)) printf("     !! vypada to, ze pouzivas Heap_Insert, ne sift-down\n");
  CHECK(names_are(b, b_in, 5));              /* vstupní pole se nemění (const) */
  print(&h);
  Data_t d;
  CHECK(Heap_DeleteMin(&h, &d) && strcmp(d.name, "A") == 0);   /* halda funguje dál */
  CHECK(Heap_Insert(&h, P("AA")) && Heap_IsValid(h));
  Heap_Destruct(&h);

  CHECK(Heap_Init(&h));
  CHECK(Heap_Build(&h, b, 1));               /* jediný prvek: cyklus se nesmí zacyklit */
  CHECK(h.count == 1 && h.maxItems == 4);    /* bez realokace */
  Heap_Destruct(&h);
  CHECK(Heap_Init(&h));
  CHECK(Heap_Build(&h, b, 0));               /* prázdné pole -> prázdná halda */
  CHECK(h.count == 0);
  Heap_Destruct(&h);

  CHECK(Heap_Init(&h));
  for (int i = 0; i < 1000; i++) {
    snprintf(name, sizeof(name), "n%04d", 999 - i);          /* sestupně = nejhorší pro sift-down */
    big[i] = P(name);
  }
  CHECK(Heap_Build(&h, big, 1000));
  CHECK(h.count == 1000 && Heap_IsValid(h));
  CHECK(strcmp(h.array[0].name, "n0000") == 0);
  CHECK(!Heap_Build(NULL, b, 5));
  Heap_Destruct(&h);

  TEST_SECTION("Pamet");
  CHECK(myAllocLive() == 0);
  return TEST_SUMMARY();
}
