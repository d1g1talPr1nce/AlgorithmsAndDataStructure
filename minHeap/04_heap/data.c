#include "data.h"
#include <stdio.h>
#include <string.h>

int Data_Cmp(const Data_t *d1, const Data_t *d2)
{
  return strcmp(d1->name, d2->name);
}

void Data_Print(const Data_t *data)
{
  printf("Name=%s, age=%0.1lf, weight=%0.1lf, height=%0.1lf\n",
         data->name, data->age, data->weight, data->height);
}
