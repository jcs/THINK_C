
/*
 *  ferror.c
 *
 *  Copyright (c) 1991 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdio.h"


int
(ferror)(FILE *fp)
{
	return(ferror(fp));
}


int
(feof)(FILE *fp)
{
	return(feof(fp));
}


void
clearerr(FILE *fp)
{
	fp->eof = fp->err = 0;
}
