/*
	Routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.

	The name of this file is purely historical and does not really
	reflect the two functions defined here.
*/

#ifndef _Quickdraw_
#include "Quickdraw.h"
#endif

#ifndef _EventMgr_
#include "EventMgr.h"
#endif

extern Boolean _inited;

#line 0 wputs()
void wputs(s)
register char *s;
{
	Init_stdio();
	
	while (*s)
	{
		putch(*s);
		s++;
	}
}

#line 0 kbhit()
int	kbhit()
{
EventRecord the_Event;	/* holds the event record	*/

	if (! _inited) InitGraf(&thePort);

	EventAvail(keyDownMask+autoKeyMask,&the_Event); /* get event */

	return(the_Event.what);
}
