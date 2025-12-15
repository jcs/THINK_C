/*
	Routines for LightspeedC

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.
*/


#ifndef	_stdioh_
#include	"stdio.h"
#endif

#ifndef	_ctypeh_
#include	"ctype.h"
#endif


#line 0 toint()
int	toint(c)
char	c;
{
	if (! isxdigit(c))
		return(-1);
		
	if (isdigit(c))
		return(c-'0');
	else
		return(toupper(c)-'A'+10);
}

#line 0 toupper()
int	toupper(c)
char	c;
{
	return( (c>='a')&&(c<='z') ? (c-('a'-'A')) : c );
}

#line 0 tolower()
int	tolower(c)
char	c;
{
	return( (c>='A')&&(c<='Z') ? (c+('a'-'A')) : c );
}


#line 0 _toupper()
int	_toupper(c)
char	c;
{
	return(c-('a'-'A')); 
}

#line 0 _tolower()
int	_tolower(c)
char	c;
{
	return(c+('a'-'A'));
}

#line 0 isupper()
int	isupper(c)
char c;
{
	return( (c>='A')&&(c<='Z') );
}


#line 0 islower()
int	islower(c)
char c;
{
	return( (c>='a')&&(c<='z')  );
}


