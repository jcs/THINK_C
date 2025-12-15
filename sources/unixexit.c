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

#line 0 exit

void exit()
{
	ExitToShell();
}

#line 0 _exit

void _exit()
{
	ExitToShell();
}

#define	AutoInt7		(*(long*) 0x7C)
#define	ROMBase			(*(long*) 0x2AE)
#define	MaskPtr			(*(long*) 0x31A)

#line 0 abort

void abort()
{

	if ((AutoInt7 & MaskPtr) < ROMBase)
		DebugStr("\pAbort");

	ExitToShell();
}
