/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#ifndef	_unixh_
#include "unix.h"
#endif

#line 0 setmem

void setmem(p,n,c)
register char *p;
register unsigned n;
register char c;
{
	while (n--)
		*p++ = c;
}

#line 0 repmem

void repmem(s,v,lv,nv)
register char *s, *v;
register int lv,nv;
{
register char *p;
register int i;
	
	while (nv--)
		for (p=v, i=lv; i; i--)
			*s++ = *p++;
}

#line 0 movmem

void movmem(s,d,n)
char *s,*d;
unsigned n;
{
	BlockMove(s,d,n);
}

