/*!
 * \file   list.c
 * \brief  Linked list – DOPLŇ funkce označené TODO.
 */
#include "list.h"
#include "mymalloc.h"
#include <stdbool.h>

#define UNUSED(x) (void)(x)

/* ======================= HOTOVÉ – vzor ======================= */
bool List_Init(tList *list)
{
  if (list == NULL) return false;
  list->head = NULL;
  list->count = 0;
  return true;
}

size_t List_Count(const tList *list)
{
  if (list == NULL) return 0;

  size_t n = 0;
  tNode *akt = list->head;      /* začni na prvním uzlu      */
  while (akt != NULL) {         /* dokud nejsi za koncem     */
    n++;
    akt = akt->next;            /* přeskoč na další uzel     */
  }
  return n;
}

/* ======================= TODO ======================= */
bool List_InsertFirst(tList *list, tData value)
{
	if(list == NULL) return false;
	
	tNode *novy = myMalloc(sizeof(tNode));
	if(novy == NULL) return false;
	novy->next = list->head;
	list->head = novy;
	novy->data =value;
	list->count++;
	return true;

}

bool List_InsertLast(tList *list, tData value)
{
  /* TODO
   * Nový uzel má next = NULL (bude poslední).
   * Prázdný seznam?  -> stane se z něj head.
   * Jinak dojdi na POSLEDNÍ uzel (ten, jehož next == NULL)
   * a připoj nový za něj.
   */
   if(list == NULL) return false;
   if(list->head == NULL)
   {
	tNode *novy = myMalloc(sizeof(tNode));
	if(novy == NULL) return false;
	list->head = novy;
	novy->next = NULL;
	novy->data = value;
	list->count++;
	return true;

   }
   tNode *ptrNext = list->head;
   while(ptrNext->next != NULL)
   {
	ptrNext = ptrNext->next;
   }
   tNode *novy = myMalloc(sizeof(tNode));
   if(novy == NULL) return false;
   ptrNext->next = novy;	
   ptrNext = NULL;
   novy->next = NULL;
   novy->data = value;
   list->count++;
   return true;
}

tNode *List_Find(const tList *list, tData value)
{
 if(list == NULL) return NULL;
 tNode *ptrNext;
 for(ptrNext = list->head; ptrNext != NULL;ptrNext = ptrNext->next)
 {
	 if(ptrNext->data == value)
	 {
		 return ptrNext;
	 }
 }
 return NULL;
}

bool List_Remove(tList *list, tData value)
{
  /* TODO
   * Potřebuješ DVA ukazatele: předchozí (prev) a aktuální (akt).
   * Při nalezení: prev->next = akt->next, myFree(akt).
   * Ale co když je hledaný uzel hned head (prev neexistuje)?
  */ 
if(list == NULL) return false;
tNode *prev = NULL;
tNode *akt;

for(akt = list->head; akt != NULL; akt = akt->next)
{
	if(akt->data == value) break;
	prev = akt;
}
 if(akt == NULL) return false;
 if(prev == NULL){
 list->head = akt->next;
}else
{
 prev->next = akt->next;
}
myFree(akt);
list->count--;
return true;

}

void List_Destruct(tList *list)
{
	if(list == NULL || list->head == NULL) return; 
	tNode *ptrCurrentNode = list->head;
	tNode *ptrNextNode;
	while(ptrCurrentNode != NULL){
	 ptrNextNode = ptrCurrentNode->next;
	 myFree(ptrCurrentNode);
	 ptrCurrentNode = ptrNextNode;
	}
list->head = NULL;
list->count = 0;
}
