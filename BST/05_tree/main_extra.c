#include "tree_extra.h"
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

static void build(Tree *t, const char **names, size_t n)
{
  Tree_Init(t);
  for (size_t i = 0; i < n; i++) Tree_Insert(t, P(names[i]));
}

static void print_node(TreeNode *n) { printf("%s ", n->data.name); }
static void print(Tree t, const char *label)
{
  printf("     %s (in-order): ", label);
  Tree_Process(t, print_node, IN_ORDER);
  printf("\n");
}

/* ruční uzel – pro stromy, které Tree_Insert nikdy nevytvoří */
static TreeNode *mk(const char *name, TreeNode *l, TreeNode *r)
{
  TreeNode *n = myMalloc(sizeof(TreeNode));
  n->data = P(name);
  n->left = l;
  n->right = r;
  return n;
}
static Tree manual(TreeNode *root, unsigned cnt)
{
  Tree t;
  t.root = root;
  t.nodeCount = cnt;
  return t;
}

int main(void)
{
  setvbuf(stdout, NULL, _IONBF, 0);
  Tree t;
  long live0 = myAllocLive();

  /*            M
   *          /   \
   *         F     T
   *        / \   / \
   *       B   H P   X        */
  const char *vyv[] = {"M", "F", "T", "B", "H", "P", "X"};
  /* A-B-C-D-E: degenerovaný (seřazený vstup) */
  const char *ser[] = {"A", "B", "C", "D", "E"};
  const char *lev[] = {"M", "F", "B"};          /* jen doleva  */
  const char *prv[] = {"M", "T"};               /* kořen je minimum */

  /* ------------------------------------------------------------ */
  TEST_SECTION("Tree_Min  ★");
  Tree_Init(&t);
  CHECK(Tree_Min(t) == NULL);
  build(&t, vyv, 7);
  CHECK(Tree_Min(t) != NULL && strcmp(Tree_Min(t)->name, "B") == 0);
  CHECK(t.root && t.root->left && t.root->left->left &&
        Tree_Min(t) == &t.root->left->left->data);     /* ukazatel DO stromu, ne kopie */
  Tree_Clear(&t);
  build(&t, ser, 5);
  CHECK(Tree_Min(t) != NULL && strcmp(Tree_Min(t)->name, "A") == 0);
  Tree_Clear(&t);
  build(&t, prv, 2);
  CHECK(Tree_Min(t) != NULL && strcmp(Tree_Min(t)->name, "M") == 0);
  Tree_Clear(&t);
  build(&t, (const char *[]){"Q"}, 1);
  CHECK(Tree_Min(t) != NULL && strcmp(Tree_Min(t)->name, "Q") == 0);
  Tree_Clear(&t);

  /* ------------------------------------------------------------ */
  TEST_SECTION("Tree_Height  ★");
  Tree_Init(&t);
  CHECK(Tree_Height(t) == 0);
  build(&t, (const char *[]){"Q"}, 1);
  CHECK(Tree_Height(t) == 1);
  Tree_Clear(&t);
  build(&t, prv, 2);
  CHECK(Tree_Height(t) == 2);
  Tree_Clear(&t);
  build(&t, vyv, 7);
  CHECK(Tree_Height(t) == 3);
  Tree_Insert(&t, P("Y"));  Tree_Insert(&t, P("Z"));   /* X -> Y -> Z vpravo */
  CHECK(Tree_Height(t) == 5);
  Tree_Clear(&t);
  build(&t, ser, 5);
  CHECK(Tree_Height(t) == 5);                           /* = n, nejhorší případ */
  Tree_Clear(&t);
  build(&t, lev, 3);
  CHECK(Tree_Height(t) == 3);                           /* nejhlubší je VLEVO */
  Tree_Clear(&t);

  /* ------------------------------------------------------------ */
  TEST_SECTION("Tree_CountLeaves  ★");
  Tree_Init(&t);
  CHECK(Tree_CountLeaves(t) == 0);
  build(&t, (const char *[]){"Q"}, 1);
  CHECK(Tree_CountLeaves(t) == 1);                      /* kořen bez dětí je list */
  Tree_Clear(&t);
  build(&t, vyv, 7);
  CHECK(Tree_CountLeaves(t) == 4);
  Tree_Insert(&t, P("A"));                              /* B přestane být list, A je */
  CHECK(Tree_CountLeaves(t) == 4);
  Tree_Insert(&t, P("G"));                              /* H přestane, G je */
  Tree_Insert(&t, P("I"));                              /* I je další list u H */
  CHECK(Tree_CountLeaves(t) == 5);
  Tree_Clear(&t);
  build(&t, ser, 5);
  CHECK(Tree_CountLeaves(t) == 1);
  Tree_Clear(&t);
  build(&t, prv, 2);
  CHECK(Tree_CountLeaves(t) == 1);
  Tree_Clear(&t);

  /* ------------------------------------------------------------ */
  TEST_SECTION("Tree_ToArray  ★★");
  Data_t arr[16];
  Tree_Init(&t);
  CHECK(Tree_ToArray(t, NULL) == false);
  CHECK(Tree_ToArray(t, arr) == true);                  /* prázdný -> nic, ale true */
  {
    const char *in[]  = {"Petr", "Jana", "Tom", "Adam", "Karel", "Zuzana", "Bob", "Ema"};
    const char *out[] = {"Adam", "Bob", "Ema", "Jana", "Karel", "Petr", "Tom", "Zuzana"};
    build(&t, in, 8);
    print(t, "strom");
    for (size_t i = 0; i < 16; i++) arr[i] = P("?");
    CHECK(Tree_ToArray(t, arr) == true);
    bool ok = true;
    for (size_t i = 0; i < 8; i++) {
      if (strcmp(arr[i].name, out[i]) != 0) ok = false;
    }
    CHECK(ok);
    CHECK(strcmp(arr[8].name, "?") == 0);               /* nepsat ZA konec */
    CHECK(arr[0].age == 4.0 && arr[7].age == 6.0);       /* celé Data_t, ne jen jméno */
    printf("     pole: ");
    for (size_t i = 0; i < 8; i++) printf("%s ", arr[i].name);
    printf("\n");
    CHECK(Tree_Get_Count(t) == 8);
    Tree_Clear(&t);
  }
  build(&t, ser, 5);
  CHECK(Tree_ToArray(t, arr) == true);
  CHECK(strcmp(arr[0].name, "A") == 0 && strcmp(arr[4].name, "E") == 0);
  Tree_Clear(&t);
  {   /* dvakrát po sobě – žádný "zapomenutý" globální index */
    build(&t, vyv, 7);
    Data_t a1[7], a2[7];
    Tree_ToArray(t, a1);
    Tree_ToArray(t, a2);
    CHECK(strcmp(a2[0].name, "B") == 0 && strcmp(a2[6].name, "X") == 0);
    CHECK(strcmp(a1[3].name, "M") == 0 && strcmp(a2[3].name, "M") == 0);
    Tree_Clear(&t);
  }

  /* ------------------------------------------------------------ */
  TEST_SECTION("Tree_IsValid  ★★★");
  Tree_Init(&t);
  CHECK(Tree_IsValid(t) == true);
  build(&t, vyv, 7);
  CHECK(Tree_IsValid(t) == true);
  Tree_Clear(&t);
  build(&t, ser, 5);
  CHECK(Tree_IsValid(t) == true);
  Tree_Clear(&t);

  /* M s levým dítětem Z: chyba hned u rodiče */
  t = manual(mk("M", mk("Z", NULL, NULL), NULL), 2);
  CHECK(Tree_IsValid(t) == false);
  Tree_Clear(&t);
  /* M s pravým dítětem C */
  t = manual(mk("M", NULL, mk("C", NULL, NULL)), 2);
  CHECK(Tree_IsValid(t) == false);
  Tree_Clear(&t);

  /*  PAST:      M          F < R  sedí,  ale R je v LEVÉM podstromu M
   *            /           a R > M  ->  není BST
   *           F
   *            \
   *             R                                                       */
  t = manual(mk("M", mk("F", NULL, mk("R", NULL, NULL)), NULL), 3);
  CHECK(Tree_IsValid(t) == false);
  Tree_Clear(&t);
  /*  PAST zrcadlově:  M -> pravé T -> levé C  (C < M v pravém podstromu)  */
  t = manual(mk("M", NULL, mk("T", mk("C", NULL, NULL), NULL)), 3);
  CHECK(Tree_IsValid(t) == false);
  Tree_Clear(&t);
  /*  PAST hluboko:    M
   *                 /   \
   *                F     T
   *               / \   / \
   *              B   H P   X
   *                   \
   *                    N     <- N > M, ale leží vlevo od M               */
  t = manual(mk("M", mk("F", mk("B", NULL, NULL), mk("H", NULL, mk("N", NULL, NULL))),
                     mk("T", mk("P", NULL, NULL), mk("X", NULL, NULL))), 8);
  CHECK(Tree_IsValid(t) == false);
  Tree_Clear(&t);
  /*  stejný tvar, ale místo N je J (J < M) -> platný                      */
  t = manual(mk("M", mk("F", mk("B", NULL, NULL), mk("H", NULL, mk("J", NULL, NULL))),
                     mk("T", mk("P", NULL, NULL), mk("X", NULL, NULL))), 8);
  CHECK(Tree_IsValid(t) == true);
  Tree_Clear(&t);
  /*  duplicita: M vlevo pod M  (pravidlo je OSTRÉ: <, >)                  */
  t = manual(mk("M", mk("M", NULL, NULL), NULL), 2);
  CHECK(Tree_IsValid(t) == false);
  Tree_Clear(&t);
  /*  hodnota přesně na mezi: M -> F -> pravé M                            */
  t = manual(mk("M", mk("F", NULL, mk("M", NULL, NULL)), NULL), 3);
  CHECK(Tree_IsValid(t) == false);
  Tree_Clear(&t);

  /* ------------------------------------------------------------ */
  TEST_SECTION("Pamet");
  CHECK(myAllocLive() == live0);

  return TEST_SUMMARY();
}
