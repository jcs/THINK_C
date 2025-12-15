/*
	scanf routines for LightspeedCª

	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved.
*/


#ifndef _stdioh_
#include "stdio.h"
#endif

#ifndef _setjmph_
#include "setjmp.h"
#endif

extern int (*_scanf_input)();		/* global pointer to function for input */
extern int (*_scanf_putback)();		/* global pointer to function for putback */
extern int _scanf_scan();			/* function to handle formatting */
extern jmp_buf _scanf_env;			/* for error exit context switch */

static FILE *globalwho;		/* pointer to indicate stream for input */

static
int from_stream()
{
	return(fgetc(globalwho));	/* get chararacter from stream and return it */
}

static
put_back_into_stream(x)
int x;
{
	if ((ungetc(x,globalwho))!= x) longjmp(_scanf_env, EOF);
}


static
int setup(who)
register FILE *who;
{
	globalwho = who;
	
	if	((!who)||(!who->InUse)||(!who->rd)) return(EOF);
		
	_scanf_input = from_stream;
	_scanf_putback = put_back_into_stream;
	
	return (0);
}	

#line 0 scanf()
int scanf(fmt)
char *fmt;
{
	if (setup(stdin)) return (EOF);
	return(_scanf_scan(&fmt));
}


#line 0 cscanf()
int cscanf(fmt)
char *fmt;
{
	if (setup(_console)) return (EOF);
	return(_scanf_scan(&fmt));
}


#line 0 fscanf()
int fscanf(who,fmt)
FILE *who;
char *fmt;
{
	if (setup(who)) return (EOF);
	return(_scanf_scan(&fmt));
}

