/*!
 * \file   data.h
 * \brief  Data_t jako ve školním projektu. Porovnává se podle JMÉNA.
 */
#ifndef DATA_H_
#define DATA_H_

#include <stdbool.h>

typedef struct {
  char   name[255];  /*!< jméno osoby  */
  double age;        /*!< věk          */
  double weight;     /*!< váha         */
  double height;     /*!< výška        */
} Data_t;

/*! < 0 když d1 < d2, 0 když jsou stejné, > 0 když d1 > d2 (strcmp jmen). */
int  Data_Cmp(const Data_t *d1, const Data_t *d2);

/*! Vypíše data na stdout. */
void Data_Print(const Data_t *data);

#endif
