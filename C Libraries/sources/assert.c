
/*
 *  assert.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "assert.h"
#include "stdio.h"
#include "stdlib.h"


int
__assert(expr, file, line)
char *expr, *file;
int line;
{
	fprintf(stderr, "Assertion failed: %s, file %s, line %d\n", expr, file, line);
	abort();
}
