/*!
 * \file   fsm.h
 * \brief  Konečný automat – dvě jednoduché úlohy, každá = jedna funkce.
 *
 *  Úloha 1: Is_Decimal    – rozhodni, zda je řetězec desetinné číslo.
 *  Úloha 2: Remove_Quoted – odstraň z textu vše, co je v uvozovkách.
 */
#ifndef FSM_H
#define FSM_H

#include <stdbool.h>
#include <stddef.h>

/* ============================ ÚLOHA 1 ============================ */
/*! Stavy automatu pro desetinné číslo.
 *
 *  Povolený tvar:   [-] cislice+ [ . cislice+ ]
 *  Ano:  "0"  "42"  "-7"  "3.14"  "-0.5"
 *  Ne:   ""  "-"  ".5"  "5."  "1.2.3"  "12a"  "+3"  " 1"
 */
typedef enum {
  ST_START,   /*!< zatím nic nepřečteno                    */
  ST_MINUS,   /*!< přečteno '-'                            */
  ST_INT,     /*!< čteme číslice před tečkou   (PŘIJÍMACÍ) */
  ST_DOT,     /*!< právě přečtena tečka                    */
  ST_FRAC,    /*!< čteme číslice za tečkou     (PŘIJÍMACÍ) */
  ST_ERROR    /*!< chyba – odsud už se nikdy neodchází     */
} tState;

typedef enum {
 ST_ZACATEK,
 ST_1SLASH,
} state2;



/*! Vrátí true, pokud \a str je desetinné číslo podle tvaru výše.
 *  NULL -> false. */
bool Is_Decimal(const char *str);

/* ============================ ÚLOHA 2 ============================ */
/*! Zkopíruje \a in do \a out, ale vynechá vše mezi uvozovkami
 *  VČETNĚ samotných uvozovek. Výstup ukonči '\0'.
 *  Vrací počet znaků zapsaných do \a out (bez '\0').
 *
 *  "ahoj \"svete\" jak"  ->  "ahoj  jak"
 *  "a\"b\"c\"d\"e"       ->  "ace"
 *  "a\"neukonceno"       ->  "a"
 *
 *  \a out má alespoň strlen(in)+1 bajtů. NULL vstup/výstup -> 0. */
size_t Remove_Quoted(const char *in, char *out);

#endif
