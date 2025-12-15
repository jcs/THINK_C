
/*
 *  system.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdlib.h"


char *
getenv(s)
char *s;
{
	return(NULL);		/*  not available  */
}


int
system(s)
char *s;
{
	return(0);			/*  not available  */
}
