/*!
 * \file   vector_extra.c
 * \brief  Další funkce vektoru – DOPLŇ funkce označené TODO.
 */
#include "vector_extra.h"
#include "mymalloc.h"
#include "vector.h"

#define UNUSED(x) (void)(x)

bool Vector_IndexOf(const tVector *v, tData value, size_t *index)
{
	if(v == NULL || index == NULL) return false;
	for(size_t i = 0;i<v->count;i++){
		if(v->items[i] == value)
		{
		*index = i;
		return true;	
		}
	}
	return false;
}

void Vector_Reverse(tVector *v)
{
  if(v == NULL) return;
  if(v->count == 0) return;
  tData help;
  size_t index = v->count -1;
  size_t iloop = index;
  for(size_t i = 0;i <= (iloop /2);i++)
  {
  help = v->items[i];
  v->items[i] = v->items[index];
  v->items[index] = help;
  index--;
  }
}

bool Vector_Clone(tVector *dst, const tVector *src)
{
  if(src == NULL || dst == NULL ||  src->items == NULL) return false;
  tData *newVector = myMalloc(src->capacity*sizeof(tData));
  if(newVector == NULL) return false;
  dst->items = newVector;
  dst->count = src->count;
  dst->capacity = src->capacity;
  for(size_t i = 0; i < src->count;i++)
  {
   dst->items[i] = src->items[i];  	
  }
  return true;

}

bool Vector_Shrink(tVector *v){
	if(v == NULL || v->items == NULL) return false;
	if(VECTOR_START_CAPACITY > v->capacity/2) return false;
	if(v->count*4 < v->capacity)
	{
		tData *newVector = myRealloc(v->items, (v->capacity/2)*sizeof(tData));
		if(newVector == NULL) return false;
		v->capacity = v->capacity/2;
		v->items = newVector;
		return true;
	}
	return false;
}

size_t Vector_RemoveAll(tVector *v, tData value)
{	
	if(v == NULL || v->items == NULL) return 0;
	size_t w = 0;

	for(size_t r = 0; r<v->count;r++)
	{
		if(v->items[r] != value)
		{
		v->items[w] = v->items[r];
		w++;
		}
	}
	size_t smazano = v->count - w;
	v->count = w;
	return smazano;
}


