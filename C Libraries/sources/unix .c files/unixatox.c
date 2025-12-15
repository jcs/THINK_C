/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

 
#ifndef	_ctypeh_
#include	"ctype.h"
#endif

#line 0 atoi

int atoi(s)
register char *s;
{
register char signflag = 0;
register int r=0;

	while (isspace(*s)) s++;
		
	if (*s=='-')
		{
			signflag = 1;
			s++;
		}
	else
	 	if (*s=='+') s++;

	while (isdigit(*s)) 
		r = r * 10 + (*s++ - '0');
	
	return (signflag?-r:r);
}


#line 0 atol

long atol( s )
register char *s;
{
register char signflag = 0;
register long r=0;

	while (isspace(*s)) s++;
		
	if (*s=='-')
		{
			signflag = 1;
			s++;
		}
	else
	 	if (*s=='+') s++;

	while (isdigit(*s)) 
		r = r * 10 + (*s++ - '0');
	
	return (signflag?-r:r);
}
