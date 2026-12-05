/*!
 * \file   heap_extra.h
 * \brief  Další funkce haldy. Používá tvůj heap.c (Init, Insert, DeleteMin...).
 */
#ifndef HEAP_EXTRA_H
#define HEAP_EXTRA_H

#include "heap.h"

/*! ★☆☆  Ověří, že pole \a heap je platná MIN-halda:
 *  pro každý prvek kromě kořene platí rodič <= prvek (přes Data_Cmp).
 *  Prázdná halda je platná.
 *  Nápověda: stačí JEDEN cyklus přes všechny prvky a porovnat s rodičem. */
bool Heap_IsValid(tHeap heap);

/*! ★★☆  Seřadí pole \a arr (n prvků) VZESTUPNĚ podle Data_Cmp
 *  pomocí haldy (heapsort): vlož vše do pomocné haldy, pak opakovaně
 *  DeleteMin a zapisuj zpět do arr. Pomocnou haldu nakonec ZRUŠ.
 *  arr == NULL / selhání -> false. n == 0 -> true.
 *  Použij své funkce Heap_Init / Heap_Insert / Heap_DeleteMin / Heap_Destruct. */
bool Heap_Sort(Data_t *arr, size_t n);

/*! ★★★  Vytvoří haldu z pole \a arr Floydovou metodou v O(n):
 *  1) halda je už inicializovaná (Heap_Init) a PRÁZDNÁ; když n > maxItems,
 *     zvětši pole na PŘESNĚ n prvků (myRealloc přes pomocný ukazatel)
 *  2) zkopíruj arr do heap->array, count = n
 *  3) zavolej sift-down na indexy n/2-1, n/2-2, ..., 1, 0  (odspodu nahoru)
 *  NESMÍŠ volat Heap_Insert (to by bylo O(n log n)) – test to pozná
 *  podle výsledného pořadí.
 *  heap == NULL / arr == NULL (při n > 0) / selhání -> false.
 *  POZOR na cyklus dolů se size_t: kdy skončí "i >= 0"?  */
bool Heap_Build(tHeap *heap, const Data_t *arr, size_t n);

#endif
