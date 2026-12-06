/*!
 * \file   hash.c
 * \brief  Tvoje řešení hashovací tabulky.
 */
#include "hash.h"
#include "data.h"
#include "mymalloc.h"

#include <stdbool.h>
#include <string.h>

#define UNUSED(x) (void)x

bool HashTable_Init(HashTable *table, size_t size)
{
	if(table == NULL || size == 0) return false;
        HashNode **polePointeru = myMalloc(sizeof(HashNode *)*size);
	if(polePointeru == NULL) return false;
	table->buckets = polePointeru;
	for(size_t i = 0; i < size; i++){
		polePointeru[i] = NULL;
	}
        table->count = 0;
	table->size = size;
	return true;

}

size_t HashTable_Hash(const HashTable *table, const char *key)
{
	if(table == NULL || key == NULL) return 0;
	unsigned int h = 0;
	int delkaKlice = strlen(key);
	for(size_t i = 0; i < delkaKlice;i++){
		h = h*31 + (unsigned char)key[i];
	}
	return h % table->size;	

}
bool HashTable_Insert(HashTable *table, Data_t data)
{	
	if(table == NULL) return false;
	size_t index = HashTable_Hash(table, data.name);
	for(HashNode *ptr = table->buckets[index]; ptr != NULL; ptr = ptr->next){
		if(Data_Cmp(&ptr->data,&data) == 0){
			return false;
		}
	}
	HashNode *newEntry = myMalloc(sizeof(HashNode));
	if(newEntry == NULL) return false;
	HashNode *tmp = table->buckets[index];
        newEntry->next = tmp;
	table->buckets[index] = newEntry;
	newEntry->data = data;
	table->count++;
	return true;
}

Data_t *HashTable_Find(HashTable table, const char *key)
{
  if(table.buckets == NULL || key == NULL) return NULL;
  size_t index = HashTable_Hash(&table, key);
  for(HashNode *ptr = table.buckets[index]; ptr != NULL; ptr = ptr->next){
  	if(strcmp(ptr->data.name, key) == 0){
	   return &ptr->data;
	} 
  }
  return NULL;
}

bool HashTable_Replace(HashTable *table, Data_t data)
{
 if(table == NULL) return false;
 size_t index = HashTable_Hash(table, data.name);
 for(HashNode *ptr = table->buckets[index]; ptr != NULL; ptr = ptr->next)
 {if(strcmp(ptr->data.name, data.name) == 0){
   ptr->data = data;
   return true;  					    }	    
 }
 return false;	
}

bool HashTable_Delete(HashTable *table, const char *key)
{
 if(table == NULL || key == NULL) return false;
 size_t index = HashTable_Hash(table,key);
 HashNode *tmp = NULL;
 for(HashNode *ptr = table->buckets[index]; ptr != NULL; ptr = ptr->next){
  if(strcmp(ptr->data.name,key) == 0){
   if(tmp == NULL){
   	table->buckets[index] = ptr->next;
   }
   else{
     tmp->next = ptr->next;
   }
    myFree(ptr);
    table->count--;
    return true;    
  }
  tmp = ptr;	
 }
return false;
}

size_t HashTable_Get_Count(HashTable table)
{
	return table.count;
}

void HashTable_Process(HashTable table, HashProc proc)
{
  if(table.buckets == NULL) return;
  if(proc == NULL) return;
  for(size_t i  = 0; i < table.size; i++){
	HashNode *ptr = table.buckets[i];
	while(ptr != NULL){
	  proc(&ptr->data);
	  ptr = ptr->next;
    }
  }
}

void HashTable_Clear(HashTable *table)
{
  if(table == NULL || table->buckets == NULL) return;
  for(size_t i = 0; i < table->size;i++){
	HashNode *ptr = table->buckets[i];
	HashNode *tmp = table->buckets[i];
	while(ptr != NULL){
	tmp = ptr->next;
	myFree(ptr);
	ptr = tmp;
      }
 table->buckets[i] = NULL;  
}
table->count = 0;
}

void HashTable_Destruct(HashTable *table)
{
  HashTable_Clear(table);
  myFree(table->buckets);
  table->buckets = NULL;
  table->count = 0;
  table->size = 0;
}

bool HashTable_Resize(HashTable *table, size_t newSize)
{
	if(table == NULL || newSize == 0) return false;

	HashNode **novePole = myMalloc(newSize*sizeof(HashNode *));
	if(novePole == NULL) return false;	
	for(size_t i = 0; i < newSize;i++){
		novePole[i] = NULL;
	}

        HashTable docasna = { novePole, newSize, 0};
        for(size_t i = 0; i < table->size; i++){
	HashNode *ptr = table->buckets[i];
	while(ptr != NULL){
	HashNode *next = ptr->next;
	size_t novyIndex = HashTable_Hash(&docasna, ptr->data.name);

	ptr->next = novePole[novyIndex];
	novePole[novyIndex] = ptr;	
	ptr = next;
	}
	}
myFree(table->buckets); 

table->buckets = novePole;
table->size = newSize;
return true;

}
