/* Testy základního tree.c (Insert, Find, Delete, Process, Clear). */
#include "include/tree.h"
#include "mymalloc.h"
#include "test.h"

#include <stdio.h>
#include <string.h>

static Data_t P(const char *name)
{
  Data_t d = {0};
  strncpy(d.name, name, sizeof(d.name) - 1);
  return d;
}

/* bezpečné čtení jména – na NULL nespadne, vrátí "(NULL)" */
static const char *nm(const TreeNode *n) { return n ? n->data.name : "(NULL)"; }
static const char *dn(const Data_t *d) { return d ? d->name : "(NULL)"; }

static char buf[512];
static void cat_node(TreeNode *n) { strcat(buf, n->data.name); strcat(buf, " "); }
static const char *walk(Tree t, TreeProcessMode m)
{
  buf[0] = 0;
  Tree_Process(t, cat_node, m);
  return buf;
}
static void build(Tree *t, const char *s)        /* "M F T" -> vloží M, F, T */
{
  Tree_Init(t);
  char tmp[256];
  strcpy(tmp, s);
  for (char *p = strtok(tmp, " "); p; p = strtok(NULL, " ")) Tree_Insert(t, P(p));
}

int main(void)
{
  setvbuf(stdout, NULL, _IONBF, 0);
  Tree t;
  long live0 = myAllocLive();

  TEST_SECTION("Init / Insert");
  CHECK(Tree_Init(NULL) == false);
  CHECK(Tree_Init(&t) == true);
  CHECK(t.root == NULL && Tree_Get_Count(t) == 0);
  CHECK(Tree_Insert(NULL, P("X")) == false);
  CHECK(Tree_Insert(&t, P("Petr")) == true);
  CHECK(Tree_Insert(&t, P("Jana")) == true);
  CHECK(Tree_Insert(&t, P("Tom")) == true);
  CHECK(strcmp(nm(t.root), "Petr") == 0);
  CHECK(strcmp(nm(t.root ? t.root->left : NULL), "Jana") == 0);
  CHECK(strcmp(nm(t.root ? t.root->right : NULL), "Tom") == 0);
  CHECK(Tree_Insert(&t, P("Jana")) == false);          /* duplicita */
  CHECK(Tree_Get_Count(t) == 3);
  Tree_Clear(&t);
  CHECK(t.root == NULL && Tree_Get_Count(t) == 0);

  TEST_SECTION("Pruchody");
  build(&t, "M F T B H P X");
  CHECK(strcmp(walk(t, PRE_ORDER),  "M F B H T P X ") == 0);
  CHECK(strcmp(walk(t, IN_ORDER),   "B F H M P T X ") == 0);
  CHECK(strcmp(walk(t, POST_ORDER), "B H F P X T M ") == 0);

  TEST_SECTION("Find / Get_Data");
  CHECK(t.root && t.root->left && Tree_Find_Node(t, P("H")) == t.root->left->right);
  CHECK(Tree_Find_Node(t, P("Q")) == NULL);
  CHECK(strcmp(dn(Tree_Get_Data(Tree_Find_Node(t, P("X")))), "X") == 0);
  CHECK(Tree_Get_Data(NULL) == NULL);

  TEST_SECTION("Delete");
  Tree_Delete(&t, P("Q"));                              /* neexistuje */
  CHECK(Tree_Get_Count(t) == 7);
  Tree_Delete(&t, P("B"));                              /* list */
  CHECK(strcmp(walk(t, PRE_ORDER), "M F H T P X ") == 0);
  Tree_Delete(&t, P("F"));                              /* jedno dítě (H) */
  CHECK(strcmp(walk(t, PRE_ORDER), "M H T P X ") == 0);
  Tree_Delete(&t, P("T"));                              /* dvě děti -> P (max vlevo) */
  CHECK(strcmp(walk(t, PRE_ORDER), "M H P X ") == 0);
  Tree_Delete(&t, P("M"));                              /* kořen se 2 dětmi -> H */
  CHECK(strcmp(walk(t, PRE_ORDER), "H P X ") == 0);
  CHECK(Tree_Get_Count(t) == 3);
  Tree_Delete(&t, P("H")); Tree_Delete(&t, P("P")); Tree_Delete(&t, P("X"));
  CHECK(t.root == NULL && Tree_Get_Count(t) == 0);
  Tree_Clear(&t);

  build(&t, "M F T B H G");                             /* předchůdce má levé dítě */
  Tree_Delete(&t, P("M"));                              /* max vlevo = H, jeho G nahoru */
  CHECK(strcmp(walk(t, PRE_ORDER), "H F B G T ") == 0);
  Tree_Clear(&t);

  TEST_SECTION("Pamet");
  CHECK(myAllocLive() == live0);
  return TEST_SUMMARY();
}
