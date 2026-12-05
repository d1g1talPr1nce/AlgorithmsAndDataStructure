/*!
 * \file   heap_extra.c
 * \brief  DOPLŇ funkce.
 */
#include "heap_extra.h"
#include "data.h"
#include <mymalloc.h>
#include "heap.c"
#include "heap.h"

#define UNUSED(x) (void)(x)

static void SiftDown(tHeap *heap, size_t i)   
{
  Data_t pomocna;
  while(true){
    size_t levyPotomek = 2*i+1;
    size_t pravyPotomek = 2*i+2;
    if(levyPotomek >= heap->count){          
      return;
    }
    size_t mensi = levyPotomek;               
    if(pravyPotomek < heap->count &&
       Data_Cmp(&heap->array[pravyPotomek], &heap->array[levyPotomek]) < 0){
      mensi = pravyPotomek;
    }
    if(Data_Cmp(&heap->array[mensi], &heap->array[i]) >= 0){
      return;                          
    }
    pomocna = heap->array[i];
    heap->array[i] = heap->array[mensi];
    heap->array[mensi] = pomocna;
    i = mensi;
  }
}

bool Heap_IsValid(tHeap heap)
{
  if(heap.count <= 1 || heap.array == NULL) return true;

  size_t i = heap.count/2 - 1;                
  while(true){

  size_t levyPotomek = 2*i+1;
  size_t pravyPotomek = 2*i+2;
                                              
  if(Data_Cmp(&heap.array[levyPotomek], &heap.array[i]) < 0){  
    return false;                                               
  }
  if(pravyPotomek < heap.count){              
    if(Data_Cmp(&heap.array[pravyPotomek], &heap.array[i]) < 0){
      return false;
    }
  }
  if(i == 0) break;                           
  i = i-1;                                    
  }
 return true;
}

bool Heap_Sort(Data_t *arr, size_t n)
{
  if (arr == NULL) return false;
  if (n == 0) return true;

  tHeap h;	
  if (!Heap_Init(&h)) return false;

  for (size_t i = 0; i < n; i++) {
    if (!Heap_Insert(&h,arr[i])) {
      Heap_Destruct(&h);
      return false;
    }
  }

  for (size_t i = 0; i < n; i++){
    Heap_DeleteMin(&h, &arr[i]);}    

  Heap_Destruct(&h);
  return true;
}


static void SiftDown(tHeap *heap, size_t i)   // = smyčka z tvého DeleteMin
{
  Data_t pomocna;
  while(true){
    size_t levyPotomek = 2*i+1;
    size_t pravyPotomek = 2*i+2;
    if(levyPotomek >= heap->count){           // list → hotovo
      return;
    }
    size_t mensi = levyPotomek;               // vyber menšího potomka
    if(pravyPotomek < heap->count &&
       Data_Cmp(&heap->array[pravyPotomek], &heap->array[levyPotomek]) < 0){
      mensi = pravyPotomek;
    }
    if(Data_Cmp(&heap->array[mensi], &heap->array[i]) >= 0){
      return;                                 // je na správném místě
    }
    pomocna = heap->array[i];
    heap->array[i] = heap->array[mensi];
    heap->array[mensi] = pomocna;
    i = mensi;
  }
}

bool Heap_Build(tHeap *heap, const Data_t *arr, size_t n)
{
  if(heap == NULL || heap->array == NULL) return false;
  if(arr == NULL && n > 0) return false;

  if(n > heap->maxItems){                    
    Data_t *newArray = myRealloc(heap->array, n*sizeof(Data_t));
    if(newArray == NULL) return false;
    heap->array = newArray;
    heap->maxItems = n;
  }

  for(size_t i = 0; i < n; i++){             
    heap->array[i] = arr[i];
  }
  heap->count = n;

  if(n <= 1) return true;                   
  size_t i = n/2 - 1;                        
  while(true){
    SiftDown(heap, i);
    if(i == 0) break;                        
    i = i-1;
  }
  return true;
}
