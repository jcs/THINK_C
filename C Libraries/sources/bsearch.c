
/*
 *  bsearch.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdlib.h"


void *
bsearch(key, base, n, size, compare)
void *key, *base;
size_t n, size;
int (*compare)();
{
	register size_t i = 0, j;
	int k;
	void *guess;
	
	while (i < n) {
		j = (i + n - 1) >> 1;
		guess = (char *) base + j * size;
		if ((k = (*compare)(key, guess)) == 0)
			return(guess);
		if (k < 0)
			n = j;
		else
			i = j + 1;
	}
	return(NULL);
}
