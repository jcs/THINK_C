
/*
 *  ferror.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdio.h"


#undef ferror
int
ferror(fp)
FILE *fp;
{
	return(fp->err);
}


#undef feof
int
feof(fp)
FILE *fp;
{
	return(fp->eof);
}


void
clearerr(fp)
FILE *fp;
{
	fp->eof = fp->err = 0;
}
