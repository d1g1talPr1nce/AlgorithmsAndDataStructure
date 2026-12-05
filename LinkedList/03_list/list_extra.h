/*!
 * \file   list_extra.h
 * \brief  Další funkce spojového seznamu. Používá tvůj list.c
 *         (Init, InsertFirst, InsertLast, Destruct).
 */
#ifndef LIST_EXTRA_H
#define LIST_EXTRA_H

#include "list.h"

/*! ★★☆  Vloží \a value do VZESTUPNĚ SEŘAZENÉHO seznamu tak,
 *  aby zůstal seřazený. Stejná hodnota jde ZA existující stejné.
 *  [1,3,5] -> InsertSorted(4) -> [1,3,4,5]
 *  [1,3,5] -> InsertSorted(0) -> [0,1,3,5]   (nový head!)
 *  NULL / selhání alokace -> false.
 *  Nápověda: najdi uzel, ZA který se má vkládat (prev). */
bool List_InsertSorted(tList *list, tData value);

/*! ★★★  Odstraní a uvolní VŠECHNY uzly s hodnotou \a value.
 *  Vrátí počet odstraněných uzlů. NULL -> 0.
 *  [7,1,7,7,2,7] -> RemoveAll(7) -> [1,2], vrátí 4
 *  POZOR: po smazání uzlu se prev NEPOSOUVÁ. */
size_t List_RemoveAll(tList *list, tData value);

#endif
