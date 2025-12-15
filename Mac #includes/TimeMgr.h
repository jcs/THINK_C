
/*
 *  TimeMgr.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 *  These interfaces are based on material copyrighted
 *  by Apple Computer, Inc., 1985-1989.
 *
 */

#ifndef	_TimeMgr_
#define _TimeMgr_

#ifndef	_MacTypes_
#include "MacTypes.h"
#endif


typedef struct TMTask {
	struct QElem		*qLink;
	int					qType;
	ProcPtr				tmAddr;
	long				tmCount;
} TMTask, *TMTaskPtr;


#endif _TimeMgr_