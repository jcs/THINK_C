/*
	Routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.
*/

#ifndef _stdioh_
#include "stdio.h"
#endif

#ifndef _FileMgr_
#include "FileMgr.h"
#endif



#line 0 feof()
int	feof(who)
	FILE *who;
{
	return(who->last_error == eofErr);
}


#line 0 ferror()
int	ferror(who)
	FILE *who;
{
	return(who->last_error);
}

#line 0 clearerr()
void	clearerr(who)
	FILE *who;
{
	who->last_error = noErr;
}


#line 0 clrerr()
void	clrerr(who)
	FILE *who;
{
	who->last_error = noErr;
}

