
/*
 *  rand.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdlib.h"

static unsigned long seed = 1;


/*
 *  rand - pseudo-random number generator
 *
 */

int
rand()
{
	seed = seed * 1103515245 + 12345;
	asm {
		move.w	seed,d0			;  high word of long
		andi.w	#0x7FFF,d0		;  remove high bit
	}
}


/*
 *  srand - seed pseudo-random number generator
 *
 */

void
srand(n)
unsigned n;
{
	seed = n;
}
