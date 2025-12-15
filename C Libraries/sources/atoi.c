
/*
 *  atoi.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdlib.h"
#include "stdio.h"


int
atoi(nptr)
char *nptr;
{
	int result;
	
	if (sscanf(nptr, "%d", &result) <= 0)
		result = 0;
	return(result);
}


long
atol(nptr)
char *nptr;
{
	return(strtol(nptr, NULL, 10));
}


long
strtol(nptr, endptr, base)
char *nptr, **endptr;
int base;
{
	long result;
	int count;
	
	if (sscanf(nptr, "%?ld%n", base, &result, &count) <= 0)
		result = count = 0;
	if (endptr)
		*endptr = nptr + count;
	return(result);
}


unsigned long
strtoul(nptr, endptr, base)
char *nptr, **endptr;
int base;
{
	unsigned long result;
	int count;
	
	if (sscanf(nptr, "%?lu%n", base, &result, &count) <= 0)
		result = count = 0;
	if (endptr)
		*endptr = nptr + count;
	return(result);
}
