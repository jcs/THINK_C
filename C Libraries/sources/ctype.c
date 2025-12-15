
/*
 *  ctype.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "ctype.h"


int
(isalnum)(c)
int c;
{
	return(isalnum(c));
}


int
(isalpha)(c)
int c;
{
	return(isalpha(c));
}


int
(iscntrl)(c)
int c;
{
	return(iscntrl(c));
}


int
(isdigit)(c)
int c;
{
	return(isdigit(c));
}


int
(isgraph)(c)
int c;
{
	return(isgraph(c));
}


int
(islower)(c)
int c;
{
	return(islower(c));
}


int
(isprint)(c)
int c;
{
	return(isprint(c));
}


int
(ispunct)(c)
int c;
{
	return(ispunct(c));
}


int
(isspace)(c)
int c;
{
	return(isspace(c));
}


int
(isupper)(c)
int c;
{
	return(isupper(c));
}


int
(isxdigit)(c)
int c;
{
	return(isxdigit(c));
}


int
toupper(c)
int c;
{
	return(islower(c) ? (c ^ 0x20) : c);
}


int
tolower(c)
int c;
{
	return(isupper(c) ? (c ^ 0x20) : c);
}


#undef __ctype

#define __UPPX			(__XDIG|__UPPR)
#define __LOWX			(__XDIG|__LOWR)

char __ctype[256] = {
	__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,
	__CNTL,__WHIT,__WHIT,__WHIT,__WHIT,__WHIT,__CNTL,__CNTL,
	__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,
	__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,__CNTL,
	__SPAC,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,
	__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,
	__DIGT,__DIGT,__DIGT,__DIGT,__DIGT,__DIGT,__DIGT,__DIGT,
	__DIGT,__DIGT,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,
	__PUNC,__UPPX,__UPPX,__UPPX,__UPPX,__UPPX,__UPPX,__UPPR,
	__UPPR,__UPPR,__UPPR,__UPPR,__UPPR,__UPPR,__UPPR,__UPPR,
	__UPPR,__UPPR,__UPPR,__UPPR,__UPPR,__UPPR,__UPPR,__UPPR,
	__UPPR,__UPPR,__UPPR,__PUNC,__PUNC,__PUNC,__PUNC,__PUNC,
	__PUNC,__LOWX,__LOWX,__LOWX,__LOWX,__LOWX,__LOWX,__LOWR,
	__LOWR,__LOWR,__LOWR,__LOWR,__LOWR,__LOWR,__LOWR,__LOWR,
	__LOWR,__LOWR,__LOWR,__LOWR,__LOWR,__LOWR,__LOWR,__LOWR,
	__LOWR,__LOWR,__LOWR,__PUNC,__PUNC,__PUNC,__PUNC,__CNTL,
};
