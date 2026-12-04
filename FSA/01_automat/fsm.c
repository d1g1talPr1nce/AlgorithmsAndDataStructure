/*!
 * \file   fsm.c
 * \brief  Konečný automat – DOPLŇ dvě funkce označené TODO.
 */
#include "fsm.h"

#define UNUSED(x) (void)(x)

/* ============================ ÚLOHA 1 ============================ */
bool Is_Decimal(const char *str)
{ 
  if(str == NULL) return false;
  bool cislice = false;
  tState state = ST_START;
  int i = 0;
  while(str[i] != '\0'){
  char znak = str[i];
  switch(state){
	case ST_START:
		if(znak == '-'){
		 state = ST_MINUS;
		 break;
		}
		cislice = (znak >= '0' && znak <= '9');
		if(cislice)
		{
			state = ST_INT;
			break;
		}
		return false;
	case ST_MINUS: 
		cislice = (znak >= '0' && znak <= '9');
		if(cislice)
		{
		 	state = ST_INT;
			break;
		}
		return false;
	case ST_INT:
		cislice = (znak >= '0' && znak <= '9');
		if(cislice)
		{
			state = ST_INT;
			break;
		}
		if(znak == '.'){
		  state = ST_DOT;
		  break;
		}
		return false;
	case ST_DOT: 
		cislice = (znak >= '0' && znak <= '9');
		if(cislice)
		{
			state = ST_FRAC;
			break;
		}
		return false;
	case ST_FRAC:
		cislice = (znak >= '0' && znak <= '9');
		if(cislice)
		{
			state = ST_FRAC;
			break;
		}
		return false;
 	default:
		state = ST_ERROR;
		return false;
  }
  i++;
 }
  if(state == ST_FRAC || state == ST_INT){
  return  true;
  }
  return false;
}

/* ============================ ÚLOHA 2 ============================ */
size_t Remove_Quoted(const char *in, char *out)
{
 if(in == NULL || out == NULL) return 0;
 state2 stav = ST_ZACATEK;
 size_t  n = 0;
 int i =0;
 while(in[i] != '\0'){
 switch(stav){
 	case ST_ZACATEK:
		if(in[i] == '"')
		{
  			stav = ST_1SLASH;
			break;
		}
 		out[n] = in[i];
		n++;
		break;
	case ST_1SLASH:
		if(in[i] == '"')
		{
			stav = ST_ZACATEK;
			break;
		}
		stav = ST_1SLASH;
		break;
	default:
		break;	
 }
 i++;
 }
 out[n] = '\0';
 return n;
}
