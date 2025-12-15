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

extern long ATrapHandler : 0x28;
extern long ROMBase : 0x2AE;
extern long Lo3Bytes : 0x31A;

#define DebuggerIn() ((ATrapHandler & Lo3Bytes) < (ROMBase & Lo3Bytes))

#line 0 abort

void abort()
{

	if (DebuggerIn())
		Debugger();

	ExitToShell();
}
