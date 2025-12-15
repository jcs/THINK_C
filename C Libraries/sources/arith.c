
/*
 *  arith.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdlib.h"


int
abs(i)
int i;
{
	if (i < 0)
		return(-i);
	return(i);
}


long
labs(i)
long i;
{
	if (i < 0)
		return(-i);
	return(i);
}


div_t
div(numer, denom)
int numer, denom;
{
	div_t result;
	
	result.quot = numer / denom;
	result.rem = numer % denom;
	return(result);
}


ldiv_t
ldiv(numer, denom)
long numer, denom;
{
	ldiv_t result;
	
	result.quot = numer / denom;
	result.rem = numer % denom;
	return(result);
}
