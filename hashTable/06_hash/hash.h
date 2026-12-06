/*!
 * \file   hash.h
 * \brief  Hashovací tabulka s řešením kolizí ZŘETĚZENÍM (separate chaining).
 *         Klíčem je jméno (Data_t.name). Každá buňka pole \ref HashTable.buckets
 *         je hlava jednosměrného spojového seznamu uzlů se stejným hashem.
 *
 *    buckets
 *    [0] -> NULL
 *    [1] -> [Eva|●] -> [Adam|●] -> NULL      (kolize: stejný index)
 *    [2] -> NULL
 *    [3] -> [Petr|●] -> NULL
 *
 *  Všechny uzly alokuj přes myMalloc, uvolňuj přes myFree.
 */
#ifndef HASH_H_
#define HASH_H_

#include "data.h"

#include <stdbool.h>
#include <stddef.h>

/*! Jeden prvek tabulky = uzel spojového seznamu v buňce. */
typedef struct _HashNode {
  Data_t data;               /*!< uložená data, klíč je data.name */
  struct _HashNode *next;    /*!< další uzel ve STEJNÉ buňce      */
} HashNode;

/*! Tabulka. */
typedef struct {
  HashNode **buckets;        /*!< pole `size` ukazatelů na hlavy seznamů */
  size_t size;               /*!< počet buněk                            */
  size_t count;              /*!< počet uložených prvků                  */
} HashTable;

typedef void (*HashProc)(Data_t *data);

/*! ★  Alokuje pole \a size buněk a VŠECHNY nastaví na NULL, count = 0.
 *  table == NULL nebo size == 0 nebo selhání alokace -> false. */
bool HashTable_Init(HashTable *table, size_t size);

/*! ★  Hashovací funkce (Hornerovo schéma, základ 31):
 *      unsigned int h = 0;
 *      pro každý znak c klíče:  h = h * 31 + (unsigned char)c;
 *      výsledek = h % table->size
 *  Pozor: počítej v `unsigned int` (přetečení je v C pro unsigned
 *  definované, testy s tím počítají). */
size_t HashTable_Hash(const HashTable *table, const char *key);

/*! ★★  Vloží kopii \a data. Nový uzel dej na ZAČÁTEK seznamu v buňce
 *  (O(1), test kontroluje pořadí v řetězci).
 *  Jméno už v tabulce je -> false a nic nevkládej (žádný únik!).
 *  table == NULL / selhání alokace -> false. Úspěch -> count++. */
bool HashTable_Insert(HashTable *table, Data_t data);

/*! ★  Najde prvek podle jména. Vrátí ukazatel na data UVNITŘ tabulky
 *  (ne kopii), nenalezeno -> NULL. */
Data_t *HashTable_Find(HashTable table, const char *key);

/*! ★  Přepíše data prvku se stejným jménem jako \a data.
 *  Nenalezeno / table == NULL -> false. count se nemění. */
bool HashTable_Replace(HashTable *table, Data_t data);

/*! ★★  Smaže prvek se jménem \a key a uvolní jeho uzel. count--.
 *  Nenalezeno / table == NULL -> false.
 *  Pozor: maže se hlava řetězce / uprostřed / na konci. */
bool HashTable_Delete(HashTable *table, const char *key);

/*! Vrátí počet prvků. */
size_t HashTable_Get_Count(HashTable table);

/*! ★  Zavolá \a proc na každý prvek tabulky (pořadí: buňka 0, 1, ...,
 *  v buňce od hlavy seznamu). */
void HashTable_Process(HashTable table, HashProc proc);

/*! ★★  Uvolní všechny uzly. Pole buněk ZŮSTANE, všechny buňky = NULL,
 *  count = 0. Tabulku jde dál používat. */
void HashTable_Clear(HashTable *table);

/*! ★  Clear + uvolní i pole buněk; buckets = NULL, size = 0, count = 0. */
void HashTable_Destruct(HashTable *table);

/*! ★★★  Změní počet buněk na \a newSize a všechny prvky PŘEHASHUJE
 *  (index závisí na size, takže prvky musí do nových buněk!).
 *  1) alokuj nové pole newSize buněk (vše NULL)
 *  2) projdi všechny uzly starého pole a PŘEPOJ je (žádný nový malloc
 *     uzlů není potřeba) na začátek seznamu v nové buňce
 *  3) uvolni staré pole, nastav buckets a size
 *  table == NULL / newSize == 0 / selhání alokace -> false
 *  (při selhání zůstane tabulka beze změny). */
bool HashTable_Resize(HashTable *table, size_t newSize);

#endif
