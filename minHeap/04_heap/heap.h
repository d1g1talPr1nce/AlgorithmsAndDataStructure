/*!
 * \file   heap.h
 * \brief  MIN-halda. Stejné rozhraní jako ve školním projektu.
 *
 *  Hotové (vzor):  Heap_Init, Heap_Destruct, Heap_FindMin,
 *                  Heap_Empty, Heap_Count, Heap_Process
 *  TVŮJ ÚKOL:      1) Heap_Insert     (přidej na konec + probublej NAHORU)
 *                  2) Heap_DeleteMin  (poslední do kořene + probublej DOLŮ)
 *
 *  Pole:  rodič(i) = (i-1)/2,  levý(i) = 2*i+1,  pravý(i) = 2*i+2
 *  Porovnávej VŽDY přes Data_Cmp (Data_t je struktura, '<' na ni nefunguje).
 */
#ifndef HEAP_H
#define HEAP_H

#include "data.h"

#include <stdbool.h>
#include <stddef.h>

#define MAX_ITEMS_START 4

typedef struct {
  Data_t *array;     /*!< pole prvků na haldě (myMalloc)      */
  size_t  count;     /*!< kolik prvků je v haldě              */
  size_t  maxItems;  /*!< na kolik prvků je pole alokované    */
} tHeap;

typedef void (*heapProcessCB)(size_t index, const Data_t *);

bool         Heap_Init(tHeap *heap);
void         Heap_Destruct(tHeap *heap);
bool         Heap_FindMin(tHeap heap, Data_t *value);
bool         Heap_Empty(tHeap heap);
unsigned int Heap_Count(tHeap heap);
void         Heap_Process(tHeap heap, heapProcessCB cb);

/* ------------------------------ TODO ------------------------------ */

/*! Vloží \a insertData do min-haldy.
 *  Když je pole plné (count >= maxItems), ZDVOJNÁSOB ho přes myRealloc
 *  (přes pomocný ukazatel!). heap == NULL nebo selhání -> false. */
bool Heap_Insert(tHeap *heap, Data_t insertData);

/*! Odebere minimum (kořen). Pokud deletedValue != NULL, uloží ho tam.
 *  Prázdná halda / NULL -> false. Pole se NEzmenšuje. */
bool Heap_DeleteMin(tHeap *heap, Data_t *deletedValue);

#endif
