
/*
 *  putc.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdio.h"


int
fputs(s, fp)
register char *s;
register FILE *fp;
{
	while (*s) {
		if (putc(*s++, fp) < 0)
			return(EOF);
	}
	return(0);
}


int
puts(s)
char *s;
{
	if (fputs(s, stdout) < 0)
		return(EOF);
	return(putchar('\n'));
}


int
fputc(c, fp)
int c;
register FILE *fp;
{
	return(putc(c, fp));
}


#undef putc
int
putc(c, fp)
int c;
FILE *fp;
{
	return(fputc(c, fp));
}


#undef putchar
int
putchar(c)
{
	return(fputc(c, stdout));
}
