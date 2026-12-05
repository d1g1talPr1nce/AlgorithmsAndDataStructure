/*!
 * \file   heap.c
 * \brief  Min-halda – DOPLŇ funkce označené TODO.
 */
#include "heap.h"
#include "data.h"
#include <mymalloc.h>
#include <math.h>

#define UNUSED(x) (void)(x)

/* ======================= HOTOVÉ – vzor ======================= */
bool Heap_Init(tHeap *heap)
{
  if (heap == NULL) return false;

  heap->array = myMalloc(MAX_ITEMS_START * sizeof(Data_t));
  if (heap->array == NULL) return false;

  heap->count = 0;
  heap->maxItems = MAX_ITEMS_START;
  return true;
}

void Heap_Destruct(tHeap *heap)
{
  if (heap == NULL) return;

  myFree(heap->array);
  heap->array = NULL;
  heap->count = 0;
  heap->maxItems = 0;
}

bool Heap_FindMin(tHeap heap, Data_t *value)
{
  if (value == NULL || heap.count == 0) return false;
  *value = heap.array[0];          /* minimum je vždy v kořeni */
  return true;
}

bool Heap_Empty(tHeap heap)
{
  return heap.count == 0;
}

unsigned int Heap_Count(tHeap heap)
{
  return (unsigned int)heap.count;
}

void Heap_Process(tHeap heap, heapProcessCB cb)
{
  if (cb == NULL || heap.array == NULL) return;
  for (size_t i = 0; i < heap.count; i++) cb(i, &heap.array[i]);
}

/* ======================= TODO ======================= */
bool Heap_Insert(tHeap *heap, Data_t insertData)
{
  /* TODO
   * 1) kontroly (heap, heap->array)
   * 2) plno? -> zdvojnásob (stejně jako Vector_Append)
   * 3) zapiš na konec: array[count], count++
   * 4) SIFT-UP: dokud nejsi v kořeni a jsi MENŠÍ než rodič -> prohoď, jdi na rodiče
   */
  if(heap == NULL || heap->array == NULL) return false;
  if(heap->count == heap->maxItems){
  	Data_t *newArray = myRealloc(heap->array, sizeof(Data_t)*2*heap->maxItems);
	if(newArray == NULL) return false;
	heap->array = newArray;
	heap->maxItems = 2*heap->maxItems;
  }

  size_t i = heap->count;  
  Data_t pomocna;
  heap->array[heap->count] = insertData;
  heap->count++;
  while(true){
         if(i ==  0){
	  return true; 
	 }
	 size_t rodic = (i-1)/2;
	 if(Data_Cmp(&insertData, &heap->array[rodic]) >= 0){
	 return true;	
	}
	else{
		pomocna = heap->array[rodic];
		heap->array[rodic] = insertData;
		heap->array[i] = pomocna;
		i = rodic;
		
	}
  }
}


bool Heap_DeleteMin(tHeap *heap, Data_t *deletedValue)
{
   if(heap == NULL || heap->array == NULL || heap->count == 0) return false;   // ◄ deletedValue pryč
   if(deletedValue != NULL){                                                    // ◄ je volitelný
     *deletedValue = heap->array[0];
   }
   heap->array[0] = heap->array[heap->count-1];
   heap->count--;
   size_t i = 0;
   Data_t pomocna;
   while(true){
	size_t levyPotomek = 2*i+1;                   
	size_t pravyPotomek = 2*i+2;                   
	if(levyPotomek >= heap->count){               
	  return true;
	}
	if(pravyPotomek >= heap->count ||Data_Cmp(&heap->array[levyPotomek], &heap->array[pravyPotomek]) < 0){
		if(Data_Cmp(&heap->array[levyPotomek], &heap->array[i]) < 0){      
		  pomocna = heap->array[i];                                       
		  heap->array[i] = heap->array[levyPotomek];                      
		  heap->array[levyPotomek] = pomocna;
		  i = levyPotomek;
		}
		else{
		  return true;
		}
	}
	else{
		if(Data_Cmp(&heap->array[pravyPotomek], &heap->array[i]) < 0){    
		  pomocna = heap->array[i];                                       
		  heap->array[i] = heap->array[pravyPotomek];                     
		  heap->array[pravyPotomek] = pomocna;
		  i = pravyPotomek;
		}
		else{
		  return true;
		}
	}
   }
}
