/* Testy hashovací tabulky (06_hash). */
#include "hash.h"
#include "mymalloc.h"
#include "test.h"

#include <stdio.h>
#include <string.h>

static Data_t P(const char *name, double age)
{
  Data_t d = {0};
  strncpy(d.name, name, sizeof(d.name) - 1);
  d.age = age;
  return d;
}

/* referenční hash – podle zadání v hash.h */
static size_t ref_hash(const char *s, size_t m)
{
  unsigned int h = 0;
  for (; *s; s++) h = h * 31 + (unsigned char)*s;
  return h % m;
}

/* obsah jedné buňky jako text "C B A " (bezpečné i pro rozbitou tabulku) */
static char buf[1024];
static const char *chain(const HashTable *t, size_t i)
{
  buf[0] = 0;
  if (t->buckets == NULL || i >= t->size) return "(bez pole)";
  int guard = 0;
  for (HashNode *n = t->buckets[i]; n != NULL && guard < 100; n = n->next, guard++) {
    strcat(buf, n->data.name);
    strcat(buf, " ");
  }
  return buf;
}
static bool all_null(const HashTable *t)
{
  if (t->buckets == NULL) return false;
  for (size_t i = 0; i < t->size; i++)
    if (t->buckets[i] != NULL) return false;
  return true;
}
/* je každý prvek ve SPRÁVNÉ buňce podle aktuálního size? */
static bool all_in_right_bucket(const HashTable *t)
{
  if (t->buckets == NULL) return false;
  for (size_t i = 0; i < t->size; i++)
    for (HashNode *n = t->buckets[i]; n != NULL; n = n->next)
      if (ref_hash(n->data.name, t->size) != i) return false;
  return true;
}

static int visited;
static double age_sum;
static void visit(Data_t *d) { visited++; age_sum += d->age; }
static void birthday(Data_t *d) { d->age += 1; }

static const char *jmena[] = {"Petr", "Jana", "Tom", "Adam", "Karel", "Zuzana",
                              "Bob", "Ema", "Ivana", "Olga", "Lukas", "Marek"};
#define NJ (sizeof(jmena) / sizeof(jmena[0]))

int main(void)
{
  setvbuf(stdout, NULL, _IONBF, 0);
  long live0 = myAllocLive();
  HashTable t = {0};

  /* ------------------------------------------------------------ */
  TEST_SECTION("Init  ★");
  CHECK(HashTable_Init(NULL, 10) == false);
  CHECK(HashTable_Init(&t, 0) == false);
  CHECK(HashTable_Init(&t, 7) == true);
  CHECK(t.size == 7 && t.count == 0);
  CHECK(all_null(&t));                              /* malloc NEnuluje! */
  CHECK(myAllocLive() == live0 + 1);                /* jedno pole, žádné uzly */

  /* ------------------------------------------------------------ */
  TEST_SECTION("Hash  ★");
  {
    HashTable h100 = {NULL, 100, 0};
    CHECK(HashTable_Hash(&h100, "") == 0);
    CHECK(HashTable_Hash(&h100, "A") == 65);
    CHECK(HashTable_Hash(&h100, "Ab") == 13);       /* (65*31 + 98) % 100 = 2113 % 100 */
    CHECK(HashTable_Hash(&h100, "Ab") != HashTable_Hash(&h100, "bA"));  /* záleží na pořadí */
    const char *dlouhe = "Velmi dlouhe jmeno, pri kterem unsigned urcite pretece";
    CHECK(HashTable_Hash(&h100, dlouhe) == ref_hash(dlouhe, 100));
    CHECK(HashTable_Hash(&h100, "Žofie") == ref_hash("Žofie", 100));  /* bajty > 127 */
    bool ok = true;
    for (size_t i = 0; i < NJ; i++)
      if (HashTable_Hash(&t, jmena[i]) != ref_hash(jmena[i], 7)) ok = false;
    CHECK(ok);
  }

  /* ------------------------------------------------------------ */
  TEST_SECTION("Insert  ★★");
  CHECK(HashTable_Insert(NULL, P("X", 1)) == false);
  for (size_t i = 0; i < NJ; i++) CHECK(HashTable_Insert(&t, P(jmena[i], (double)i)) == true);
  CHECK(t.count == NJ && HashTable_Get_Count(t) == NJ);
  CHECK(all_in_right_bucket(&t));
  CHECK(myAllocLive() == live0 + 1 + (long)NJ);
  CHECK(HashTable_Insert(&t, P("Tom", 99)) == false);        /* duplicita */
  CHECK(t.count == NJ);
  CHECK(myAllocLive() == live0 + 1 + (long)NJ);              /* duplicita nic nealokovala / uklidila */
  for (size_t i = 0; i < t.size; i++) printf("     [%zu] %s\n", i, chain(&t, i));

  /* ------------------------------------------------------------ */
  TEST_SECTION("Find  ★");
  {
    Data_t *d = HashTable_Find(t, "Karel");
    CHECK(d != NULL && strcmp(d->name, "Karel") == 0 && d->age == 4.0);
    CHECK(HashTable_Find(t, "Nikdo") == NULL);
    CHECK(HashTable_Find(t, "") == NULL);
    CHECK(HashTable_Find(t, "karel") == NULL);               /* velikost písmen */
    bool ok = true;
    for (size_t i = 0; i < NJ; i++) {
      Data_t *x = HashTable_Find(t, jmena[i]);
      if (x == NULL || x->age != (double)i) ok = false;
    }
    CHECK(ok);
    if (d) d->weight = 80;                                   /* ukazatel DO tabulky */
    Data_t *d2 = HashTable_Find(t, "Karel");
    CHECK(d2 != NULL && d2->weight == 80);
  }

  /* ------------------------------------------------------------ */
  TEST_SECTION("Replace  ★");
  CHECK(HashTable_Replace(NULL, P("Tom", 1)) == false);
  CHECK(HashTable_Replace(&t, P("Nikdo", 1)) == false);
  CHECK(HashTable_Replace(&t, P("Tom", 50)) == true);
  {
    Data_t *d = HashTable_Find(t, "Tom");
    CHECK(d != NULL && d->age == 50);
  }
  CHECK(t.count == NJ);
  CHECK(myAllocLive() == live0 + 1 + (long)NJ);

  /* ------------------------------------------------------------ */
  TEST_SECTION("Process  ★");
  visited = 0; age_sum = 0;
  HashTable_Process(t, visit);
  CHECK(visited == (int)NJ);
  CHECK(age_sum == 66 - 2 + 50);                             /* 0+..+11, Tom 2 -> 50 */
  HashTable_Process(t, birthday);
  {
    Data_t *d = HashTable_Find(t, "Petr");
    CHECK(d != NULL && d->age == 1);
  }

  /* ------------------------------------------------------------ */
  TEST_SECTION("Kolize: size = 1, vše v jedné buňce");
  {
    HashTable k = {0};
    CHECK(HashTable_Init(&k, 1) == true);
    HashTable_Insert(&k, P("A", 1));
    HashTable_Insert(&k, P("B", 2));
    HashTable_Insert(&k, P("C", 3));
    HashTable_Insert(&k, P("D", 4));
    CHECK(strcmp(chain(&k, 0), "D C B A ") == 0);           /* vkládání na ZAČÁTEK */
    printf("     [0] %s\n", chain(&k, 0));
    CHECK(HashTable_Find(k, "A") != NULL);                  /* poslední v řetězci */

    TEST_SECTION("Delete  ★★");
    CHECK(HashTable_Delete(NULL, "A") == false);
    CHECK(HashTable_Delete(&k, "X") == false);
    CHECK(k.count == 4);
    CHECK(HashTable_Delete(&k, "B") == true);              /* uprostřed */
    CHECK(strcmp(chain(&k, 0), "D C A ") == 0);
    CHECK(HashTable_Delete(&k, "D") == true);              /* hlava */
    CHECK(strcmp(chain(&k, 0), "C A ") == 0);
    CHECK(HashTable_Delete(&k, "A") == true);              /* konec */
    CHECK(strcmp(chain(&k, 0), "C ") == 0);
    CHECK(HashTable_Delete(&k, "A") == false);             /* už není */
    CHECK(HashTable_Delete(&k, "C") == true);              /* poslední prvek */
    CHECK(k.buckets != NULL && k.buckets[0] == NULL);
    CHECK(k.count == 0);
    CHECK(myAllocLive() == live0 + 1 + (long)NJ + 1);      /* zbylo jen pole k */
    CHECK(HashTable_Insert(&k, P("Nova", 1)) == true);     /* jde dál používat */
    CHECK(strcmp(chain(&k, 0), "Nova ") == 0);
    HashTable_Destruct(&k);
  }
  /* mazání ve velké tabulce */
  CHECK(HashTable_Delete(&t, "Zuzana") == true);
  CHECK(HashTable_Find(t, "Zuzana") == NULL);
  CHECK(HashTable_Find(t, "Ema") != NULL);
  CHECK(t.count == NJ - 1);
  CHECK(HashTable_Insert(&t, P("Zuzana", 5)) == true);    /* po smazání jde vložit znovu */

  /* ------------------------------------------------------------ */
  TEST_SECTION("Resize  ★★★");
  {
    HashNode *uzelTom = NULL;
    size_t it = ref_hash("Tom", 7);
    if (t.buckets)
      for (HashNode *n = t.buckets[it]; n; n = n->next)
        if (strcmp(n->data.name, "Tom") == 0) uzelTom = n;
    long liveBefore = myAllocLive();

    CHECK(HashTable_Resize(NULL, 10) == false);
    CHECK(HashTable_Resize(&t, 0) == false);
    CHECK(t.size == 7 && t.count == NJ);                   /* beze změny */
    CHECK(HashTable_Resize(&t, 13) == true);
    CHECK(t.size == 13 && t.count == NJ);
    CHECK(all_in_right_bucket(&t));                        /* opravdu přehashováno */
    bool ok = true;
    for (size_t i = 0; i < NJ; i++)
      if (HashTable_Find(t, jmena[i]) == NULL) ok = false;
    CHECK(ok);
    CHECK(myAllocLive() == liveBefore);                    /* staré pole uvolněno, uzly jen přepojeny */
    CHECK(uzelTom != NULL && HashTable_Find(t, "Tom") == &uzelTom->data);  /* stejný uzel */
    for (size_t i = 0; i < t.size; i++) printf("     [%zu] %s\n", i, chain(&t, i));
    CHECK(HashTable_Resize(&t, 1) == true);                /* zmenšit: vše do jedné buňky */
    CHECK(t.size == 1 && all_in_right_bucket(&t));
    CHECK(HashTable_Resize(&t, 5) == true);
    CHECK(all_in_right_bucket(&t) && t.count == NJ);
  }

  /* ------------------------------------------------------------ */
  TEST_SECTION("Clear  ★★");
  HashTable_Clear(&t);
  CHECK(t.count == 0 && t.size == 5);
  CHECK(all_null(&t));
  CHECK(myAllocLive() == live0 + 1);                       /* zbylo jen pole */
  CHECK(HashTable_Find(t, "Petr") == NULL);
  CHECK(HashTable_Insert(&t, P("Petr", 1)) == true);
  CHECK(t.count == 1);

  /* ------------------------------------------------------------ */
  TEST_SECTION("Destruct  ★");
  HashTable_Destruct(&t);
  CHECK(t.buckets == NULL && t.size == 0 && t.count == 0);
  CHECK(myAllocLive() == live0);
  {
    HashTable e = {0};
    HashTable_Init(&e, 3);
    HashTable_Destruct(&e);                                /* prázdná tabulka */
    CHECK(myAllocLive() == live0);
  }

  return TEST_SUMMARY();
}
