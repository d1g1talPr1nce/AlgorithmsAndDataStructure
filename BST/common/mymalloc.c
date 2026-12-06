#include "mymalloc.h"
#include <stdlib.h>

static long live = 0;

void *myMalloc(size_t size) {
  void *p = malloc(size);
  if (p) live++;
  return p;
}

void *myRealloc(void *ptr, size_t size) {
  void *p = realloc(ptr, size);
  if (p && ptr == NULL) live++;   /* realloc(NULL, n) == malloc(n) */
  return p;
}

void myFree(void *ptr) {
  if (ptr) live--;
  free(ptr);
}

long myAllocLive(void) { return live; }
