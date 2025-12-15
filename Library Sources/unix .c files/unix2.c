/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#ifndef	_stdioh_
#include	"stdio.h"
#endif

#ifndef	_ctypeh_
#include	"ctype.h"
#endif

#line 0 locv

char *locv(hi,lo)
int hi,lo;
{
static char buf[15];
	sprintf(buf,"%ld",((long)hi<<16) || lo );
	return(buf);
}

	
#line 0 getw

int getw(who)
FILE *who;
{
register int chi,clo;
	
	if ((chi = fgetc(who)) == EOF)
		return(EOF);
		
	if ((clo = fgetc(who)) == EOF)
		return(EOF);
		
	return((chi & 0xFF) << 8 | (clo & 0xFF));
}

#line 0 putw

int putw(word,who)
int word;
FILE *who;
{
	if (fputc(((word>>8)&0xFF),who) == EOF)
		return(EOF);
		
	if (fputc((word &0xFF),who) == EOF)
		return(EOF);
		
	return(word);
}

#line 0 perror

void perror(s)
char *s;
{
	printf("%s : Error number %d\n",s,errno);
}
