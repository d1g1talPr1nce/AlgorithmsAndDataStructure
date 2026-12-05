/*!
 * \file   list_extra.c
 * \brief  DOPLŇ funkce.
 */
#include "list_extra.h"
#include "list.h"
#include "mymalloc.h"

#define UNUSED(x) (void)(x)

bool List_InsertSorted(tList *list, tData value)
{
  if (list == NULL) return false;
  tNode *novy = myMalloc(sizeof(tNode));
  if (novy == NULL) return false;
  novy->data = value;

  tNode *prev = NULL, *akt = list->head;
  while (akt != NULL && akt->data <= value) {   
    prev = akt;
    akt = akt->next;
  }
  novy->next = akt;                             
  if (prev == NULL) list->head = novy;          
  else              prev->next = novy;
  list->count++;
  return true;
}

size_t List_RemoveAll(tList *list, tData value)
{
 if(list == NULL) return 0;
 size_t n = 0;
 tNode *ptrCurrentNode = list->head; tNode *ptrPreviousNode = NULL; tNode *ptrNextNode;
 while(ptrCurrentNode != NULL){
 	ptrNextNode = ptrCurrentNode->next;
	if(ptrCurrentNode->data == value){
	if(ptrPreviousNode == NULL){
	  list->head = ptrNextNode;
	}
	else
	{
		ptrPreviousNode->next = ptrNextNode;
	}
	myFree(ptrCurrentNode);
	n++;
	list->count--;
	}
	else
	{
		ptrPreviousNode = ptrCurrentNode;
	}
	ptrCurrentNode = ptrNextNode;	
 }
 
return n;
}

