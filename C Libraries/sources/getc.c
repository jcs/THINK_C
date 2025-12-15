
/*
 *  getc.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdio.h"


char *
fgets(s, n, fp)
char *s;
int n;
register FILE *fp;
{
	register char *t = s;
	register int c;
	
	if (n < 1)
		return(NULL);
	while (--n) {
		if ((c = getc(fp)) < 0) {
			if (fp->eof && t != s)
				break;
			return(NULL);
		}
		*t++ = c;
		if (c == '\n')
			break;
	}
	*t = '\0';
	return(s);
}


char *
gets(s)
char *s;
{
	register FILE *fp = stdin;
	register char *t = s;
	register int c;
	
	for (;;) {
		if ((c = getc(fp)) < 0) {
			if (fp->eof && t != s)
				break;
			return(NULL);
		}
		if (c == '\n')
			break;
		*t++ = c;
	}
	*t = '\0';
	return(s);
}


int
fgetc(fp)
register FILE *fp;
{
	return(getc(fp));
}


#undef getc
int
getc(fp)
FILE *fp;
{
	return(fgetc(fp));
}


#undef getchar
int
getchar()
{
	return(fgetc(stdin));
}
