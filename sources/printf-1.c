/*
	printf routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.

	pdg - 6/11/86 - revised: split off sprintf to another module
*/

#include "fopenw.h"

#ifndef	_setjmph_
#include "setjmp.h"
#endif


extern	FILE _console_;

/*----------------------------------------------------------------------------
  some global storage to prevent excessive parameter transfer
----------------------------------------------------------------------------*/
static FILE *globalwho=NULL; /* output destination specifier */
static StdwsaveRecord saverec; /* save record for window info */
extern jmp_buf	env;		/* global error return mechanism */
extern void (*_output)();	/* global pointer to function for output */
extern int _num_count;		/* number of characters transmitted	*/


#line 0 to_file()
static void to_file(character)
char character;
{
	/* context switch back to caller of _format in case of error */
	
	if (fputc(character,globalwho) == EOF)
		longjmp(env, EOF);	

	_num_count++;		/* increment transmitted character count	*/
}


#line 0 to_StdStream()
static void to_StdStream(character)
char character;
{
	putch(character);	/* putch can't fail */
	
	_num_count++;		/* increment transmitted character count */
}

#line 0 to_DummyStream()
static void to_DummyStream(character)
char character;
{
	_num_count++;		/* increment transmitted character count */
}

#line 0 finish_format()
static int finish_format(who, count)
FILE *who;
int count;
{
	/* restore window settings */
	
	if (who->window) stdwrestore(who, &saverec);
	
	return (count);
}

#line 0 setup_format()
static int setup_format(who)
register FILE *who;
{
	/* make sure that globalwho is valid */
	
	if (!(globalwho=who)) return (EOF);
	
	/* assume output is to a file */
	
	_output = to_file;
	
	/* if standard stream */
	
	if (who->StdStream)
	{
		/* assume that we are going to the standard stream */
		
		_output = to_StdStream;
		
		/* if, for some reason, we can't write, then fake it */
		
		if (!who->wr) _output = to_DummyStream;
		else
			Init_stdio();

		/* preserve existing window settings */
		
		if (who->window) stdwsave(who, &saverec);
		
	}
	
	return (0);
}
	
int _format();	/* function to handle formatting */

#line 0 printf();
int printf(fmt)
char *fmt;
{
	if (setup_format(stdout)) return(EOF);
	return(finish_format(stdout, _format(&fmt,false)));
}

#line 0 vprintf();
int vprintf(fmt,arr)
char *fmt,*arr;
{
	if (setup_format(stdout)) return (EOF);
	return((finish_format(stdout, _format(&fmt,true))));
}


#line 0 fprintf();
int fprintf(who,fmt)
FILE *who;
char *fmt;
{
	if (setup_format(who)) return (EOF);
	return (finish_format(who, _format(&fmt,false)));
}

#line 0 vfprintf();
int vfprintf(who,fmt,arr)
FILE *who;
char *fmt,*arr;
{
	if (setup_format(who)) return (EOF);
	return (finish_format(who, _format(&fmt,true)));
}

#line 0 cprintf();
int cprintf(fmt)
char *fmt;
{
	if (setup_format(_console)) return (EOF);
	return(finish_format(_console, _format(&fmt,false)));
}

#line 0 vcprintf();
int vcprintf(fmt,arr)
char *fmt,*arr;
{
	if (setup_format(_console)) return (EOF);
	return(finish_format(_console, _format(&fmt,true)));
}
