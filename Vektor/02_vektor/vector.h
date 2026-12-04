/*!
 * \file   vector.h
 * \brief  Vektor = dynamické pole, které se samo zvětšuje.
 *
 *  Hotové (vzor):  Vector_Init, Vector_Destruct, Vector_Get
 *  TVŮJ ÚKOL:      Vector_Append, Vector_InsertAt, Vector_RemoveAt
 */
#ifndef VECTOR_H
#define VECTOR_H

#include <stdbool.h>
#include <stddef.h>

#define VECTOR_START_CAPACITY 4

typedef int tData;

typedef struct {
  tData  *items;     /*!< pole na haldě (myMalloc)               */
  size_t  count;     /*!< kolik prvků je ve vektoru               */
  size_t  capacity;  /*!< na kolik prvků je pole alokované        */
} tVector;

/*! Alokuje pole pro VECTOR_START_CAPACITY prvků, count = 0. */
bool Vector_Init(tVector *v);

/*! Uvolní pole, items = NULL, count = capacity = 0. */
void Vector_Destruct(tVector *v);

/*! Do *value uloží prvek na indexu. Neplatný index -> false. */
bool Vector_Get(const tVector *v, size_t index, tData *value);

/* ------------------------------ TODO ------------------------------ */

/*! Přidá \a value na KONEC. Když je pole plné (count == capacity),
 *  ZDVOJNÁSOB kapacitu pomocí myRealloc. Selhání / NULL -> false. */
bool Vector_Append(tVector *v, tData value);

/*! Vloží \a value na pozici \a index, prvky od index dál posune
 *  o jedno doprava. Povolený index: 0 .. count (count = na konec).
 *  Když je plno, zdvojnásob kapacitu. Neplatný index / NULL -> false.
 *  Příklad: [10,20,30], InsertAt(1, 99) -> [10,99,20,30] */
bool Vector_InsertAt(tVector *v, size_t index, tData value);

/*! Odstraní prvek na \a index, prvky za ním posune o jedno doleva.
 *  Odstraněnou hodnotu uloží do *removed (pokud removed != NULL).
 *  Povolený index: 0 .. count-1. Jinak / NULL -> false.
 *  Příklad: [10,20,30], RemoveAt(0) -> [20,30], *removed = 10 */
bool Vector_RemoveAt(tVector *v, size_t index, tData *removed);

#endif
