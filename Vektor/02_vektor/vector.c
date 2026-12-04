/*!
 * \file   vector.c
 * \brief  Implementace vektoru – DOPLŇ funkce označené TODO.
 */
#include "vector.h"
#include "mymalloc.h"

#define UNUSED(x) (void)(x)

/* ======================= HOTOVÉ – vzor ======================= */
bool Vector_Init(tVector *v)
{
  if (v == NULL) return false;

  v->items = myMalloc(VECTOR_START_CAPACITY * sizeof(tData));
  if (v->items == NULL) return false;

  v->count = 0;
  v->capacity = VECTOR_START_CAPACITY;
  return true;
}

void Vector_Destruct(tVector *v)
{
  if (v == NULL) return;

  myFree(v->items);
  v->items = NULL;
  v->count = 0;
  v->capacity = 0;
}

bool Vector_Get(const tVector *v, size_t index, tData *value)
{
  if (v == NULL || value == NULL) return false;
  if (index >= v->count) return false;

  *value = v->items[index];
  return true;
}

/* ======================= TODO ======================= */
bool Vector_Append(tVector *v, tData value)
{
 if(v == NULL || v->items == NULL) return false;
 if(v->capacity == v->count)
 {
  tData *nove = myRealloc(v->items, 2*v->capacity*sizeof(value));
  if(nove == NULL) return false;
  v->items = nove;
  v->capacity = 2*v->capacity;
  }
  v->items[v->count] = value;
  v->count++;
 return true;
}

bool Vector_InsertAt(tVector *v, size_t index, tData value)
{
if(v == NULL || v->items == NULL) return false;
if(index > v->count) return false;
if(v->count == v->capacity)
{
	tData *novy = myRealloc(v->items,2*v->capacity*sizeof(tData));
	if(novy == NULL) return false;
	v->items = novy;
	v->capacity = v->capacity*2;
}
	for(size_t i = v->count; i > index; i--)
	{
		v->items[i] = v->items[i-1];
	}
      	v->items[index] = value;	
        v->count++;
	return true;

}

bool Vector_RemoveAt(tVector *v, size_t index, tData *removed)
{
 
    if(v == NULL || v->items == NULL) return false;
    if(index >= v->count) return false;	
    if (removed != NULL) *removed = v->items[index];
    for(size_t i = index;i < v->count -1;i++)
    {
    v->items[i] = v->items[i+1];
    }
    v->count--;
    return true;
}
