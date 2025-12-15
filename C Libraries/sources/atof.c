
/*
 *  atof.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdlib.h"
#include "stdio.h"


double
atof(nptr)
char *nptr;
{
	return(strtod(nptr, NULL));
}


double
strtod(nptr, endptr)
char *nptr, **endptr;
{
	double result;
	int count;
	
	if (sscanf(nptr, "%lf%n", &result, &count) <= 0)
		result = count = 0;
	if (endptr)
		*endptr = nptr + count;
	return(result);
}
