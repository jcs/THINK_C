/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#ifndef	_stdioh_
#include	"stdio.h"
#endif

#ifndef	_ctypeh_
#include	"ctype.h"
#endif

#ifndef	_unixh_
#include "unix.h"
#endif


static int ouruid = 1;
static int ourpid = 1;

#line 0 getuid

int getuid()
{
	return(ouruid);
}

#line 0 setuid

int setuid(uid)
int	uid;
{
	ouruid = uid;
	return(0);
}

#line 0 getpid

int getpid()
{
	return(ourpid);
}

#line 0 setpid

int setpid(pid)
int	pid;
{
	ourpid = pid;
	return(0);
}

#line 0 cgetpid

char *cgetpid(sptr)
char *sptr;
{
	sprintf(sptr,"%s%05d",sptr,ourpid);
	return(sptr);
}

