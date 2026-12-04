/*!
 * \file   vector_extra.h
 * \brief  Další funkce vektoru. Používá tvůj vector.c (Append atd.).
 */
#ifndef VECTOR_EXTRA_H
#define VECTOR_EXTRA_H

#include "vector.h"

/*! ★☆☆  Najde PRVNÍ výskyt \a value a jeho index uloží do *index.
 *  Nenalezeno / NULL -> false (a *index se nemění).
 *  [10,20,30,20], IndexOf(20) -> true, *index = 1 */
bool Vector_IndexOf(const tVector *v, tData value, size_t *index);

/*! ★★☆  Otočí pořadí prvků NA MÍSTĚ (bez pomocného pole).
 *  [1,2,3,4,5] -> [5,4,3,2,1]     NULL -> nic nedělá */
void Vector_Reverse(tVector *v);

/*! ★★☆  Vytvoří v \a dst NEZÁVISLOU kopii \a src (hluboká kopie):
 *  dst dostane VLASTNÍ nově alokované pole se stejnou kapacitou
 *  a stejnými prvky. Změna dst pak nesmí ovlivnit src.
 *  \a dst je neinicializovaný (nevolej na něj Init ani Destruct).
 *  NULL / selhání alokace -> false. */
bool Vector_Clone(tVector *dst, const tVector *src);

/*! ★★☆  Zmenší kapacitu na POLOVINU, pokud je využito MÉNĚ než 25 %
 *  (count * 4 < capacity) a polovina by neklesla pod
 *  VECTOR_START_CAPACITY. Zmenšuje se JEN JEDNOU (jedna polovina).
 *  Vrací true, pokud ke zmenšení došlo, jinak false.
 *  count=3, capacity=16  -> capacity=8, true
 *  count=4, capacity=16  -> beze změny, false (přesně 25 %) */
bool Vector_Shrink(tVector *v);

/*! ★★★  Odstraní VŠECHNY výskyty \a value, pořadí ostatních zachová.
 *  Vrací počet odstraněných prvků.  NULL -> 0.
 *  [1,2,1,3,1] RemoveAll(1) -> [2,3], vrátí 3
 *  POŽADAVEK: O(n) – jeden průchod polem. Opakované volání
 *  Vector_RemoveAt je O(n²) a test na velkém vektoru to odhalí. */
size_t Vector_RemoveAll(tVector *v, tData value);

#endif
