/*!
 * \file   mymalloc.h
 * \brief  Náhrada školního mymalloc: obaluje malloc/realloc/free
 *         a počítá živé alokace, aby testy odhalily úniky paměti.
 */
#ifndef MYMALLOC_H
#define MYMALLOC_H

#include <stddef.h>

void *myMalloc(size_t size);
void *myRealloc(void *ptr, size_t size);
void  myFree(void *ptr);

/*! Počet bloků, které byly alokovány a dosud neuvolněny. */
long  myAllocLive(void);

#endif
