/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#ifndef	_stdioh_
#include	"stdio.h"
#endif


#define MacTicker	(*(long*)0x16A)

#line 0 sleep

void sleep(secs)
int secs;
{

register long beginticks,endticks;

	beginticks = MacTicker;
	endticks = beginticks + secs * 60;
	while (MacTicker < endticks)
		;
}

#line 0 ttyn

int ttyn(who)
FILE *who;
{
	if (who->StdStream)
		return(1);
	return(0);
}

#line 0 stspfp

int stspfp(p,n)
register char *p;
register int *n;
{
register int i=0, c=1;
	
	while (*p)
	{
		if (*p++ == ':')
		{
			if (i>14)
				return(-1);
			*n++ = c;
			i++;
			*(p-1) = '\0';
		}
		c++;
	}
	*n = -1;
	return(0);
}
