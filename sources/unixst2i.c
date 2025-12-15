/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#ifndef	_ctypeh_
#include	"ctype.h"
#endif

#line 0 stcd_i

int stcd_i(s,r)
register char *s;
register int *r;
{
register char *s0=s;
register char signflag = 0;

	*r = 0;
	
	while (isspace(*s)) s++;
		
	if (*s=='-')
		{
			signflag = 1;
			s++;
		}
	else
	 	if (*s=='+') s++;

	while (isdigit(*s)) 
		*r = *r * 10 + (*s++ - '0');
	
	if (signflag) *r = -*r;
			
	return (s-s0);
}

#line 0 stch_i

int stch_i(s,r)
register char *s;
register int *r;
{
register char *s0=s;
register char signflag = 0;

	*r = 0;
	
	while (isspace(*s)) s++;
	
	if (*s=='-')
	{
		signflag = 1;
		s++;
	}
	else
	 	if (*s=='+') s++;

	while (isxdigit(*s))
	{
		*r = (*r << 4) + (isdigit(*s) ? (*s-'0'):toupper(*s)-'A'+10);
		s++;
	}
	
	if (signflag) *r = -*r;
			
	return (s-s0);

}

