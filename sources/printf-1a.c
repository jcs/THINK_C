/*
	printf routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.

	pdg - 6/11/86 - revised: sprintf, vsprintf module
*/

#ifndef _stdioh_
#include "stdio.h"
#endif

#ifndef	_MacTypes_
#include "MacTypes.h"
#endif


extern void (*_output)();	/* global pointer to function for output */
static char *destination;	/* pointer to destination buffer */


#line 0 to_memory()
static void to_memory(character)
char character;
{
	*destination++ = character;
}

#line 0 xprintf()
static int xprintf(dest, fmtp, var)
char    *dest;		/* pointer to buffer space */
char    **fmtp;		/* pointer to address of format string pointer */
Boolean	var;
{
	_output = to_memory;
	destination = dest;
	if (_format(fmtp,var) == EOF) return (EOF);
	*destination = '\0';
	return(destination-dest+1);
}


#line 0 sprintf();
int sprintf(dest, fmt)
char    *dest;		/* pointer to buffer space */
char    *fmt;		/* pointer to format string */
{
	return xprintf(dest, &fmt,false);
}


#line 0 vsprintf();
int vsprintf(dest, fmt,arr)
char    *dest;		/* pointer to buffer space */
char    *fmt,*arr;	/* pointer to format string */
{
	return xprintf(dest, &fmt,true);
}
