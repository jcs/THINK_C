
/*
 *  mb/wc.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdlib.h"


int
mblen(s, n)
char *s;
size_t n;
{
	return(mbtowc(NULL, s, n));
}


int
mbtowc(pwc, s, n)
wchar_t *pwc;
char *s;
size_t n;
{
	if (s) {
		if (n == 0)
			return(-1);
		if (*s) {
			if (pwc)
				*pwc = *s;
			return(1);
		}
	}
	return(0);
}


int wctomb(s, wchar)
char *s;
wchar_t wchar;
{
	if (s) {
		*s = wchar;
		return(1);
	}
	return(0);
}


size_t
mbstowcs(pwcs, s, n)
wchar_t *pwcs;
char *s;
size_t n;
{
	size_t i;
	
	for (i = 0; i < n && (*pwcs++ = *s++); i++)
		;
	return(i);
}


size_t
wcstombs(s, pwcs, n)
char *s;
wchar_t *pwcs;
size_t n;
{
	size_t i;
	
	for (i = 0; i < n && (*s++ = *pwcs++); i++)
		;
	return(i);
}
