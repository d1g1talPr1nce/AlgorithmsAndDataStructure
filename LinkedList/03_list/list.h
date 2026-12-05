/*!
 * \file   list.h
 * \brief  Jednosměrně vázaný seznam (singly linked list).
 *
 *  Hotové (vzor):  List_Init, List_Count
 *  TVŮJ ÚKOL:      List_InsertFirst, List_InsertLast, List_Find,
 *                  List_Remove, List_Destruct
 */
#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef int tData;

/*! Jeden uzel seznamu: data + ukazatel na další uzel. */
typedef struct tNode {
  tData         data;
  struct tNode *next;   /*!< další uzel, NULL = konec seznamu */
} tNode;

/*! Seznam si pamatuje jen první uzel. */
typedef struct {
  tNode  *head;         /*!< první uzel, NULL = prázdný seznam */
  size_t  count;        /*!< počet uzlů                        */
} tList;

/*! head = NULL, count = 0. */
bool List_Init(tList *list);

/*! Projde seznam a vrátí počet uzlů (vzor průchodu). NULL -> 0. */
size_t List_Count(const tList *list);

/* ------------------------------ TODO ------------------------------ */

/*! ★☆☆  Vloží \a value na ZAČÁTEK seznamu. O(1).
 *  [2,3] -> InsertFirst(1) -> [1,2,3]
 *  NULL / selhání alokace -> false. */
bool List_InsertFirst(tList *list, tData value);

/*! ★★☆  Vloží \a value na KONEC seznamu. O(n) – musíš dojít na konec.
 *  [1,2] -> InsertLast(3) -> [1,2,3]
 *  POZOR na prázdný seznam.  NULL / selhání alokace -> false. */
bool List_InsertLast(tList *list, tData value);

/*! ★☆☆  Vrátí ukazatel na PRVNÍ uzel s hodnotou \a value,
 *  nebo NULL, pokud tam není (nebo list == NULL). */
tNode *List_Find(const tList *list, tData value);

/*! ★★★  Odstraní PRVNÍ uzel s hodnotou \a value a uvolní ho (myFree).
 *  [1,2,3] -> Remove(2) -> [1,3]
 *  Vrací true, pokud byl uzel odstraněn; nenalezeno / NULL -> false.
 *  POZOR: mazání prvního uzlu (head) je zvláštní případ. */
bool List_Remove(tList *list, tData value);

/*! ★★☆  Uvolní VŠECHNY uzly, head = NULL, count = 0.
 *  POZOR: po myFree(uzel) už nesmíš číst uzel->next. */
void List_Destruct(tList *list);

#endif
