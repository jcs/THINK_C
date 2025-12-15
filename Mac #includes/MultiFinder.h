
/*
 *  MultiFinder.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 *  These interfaces are based on material copyrighted
 *  by Apple Computer, Inc., 1985-1989.
 *
 */


#ifndef _MultiFinder_
#define _MultiFinder_

#ifndef	_MacTypes_
#include "MacTypes.h"
#endif

pascal long		MFMaxMem(long *)					= { 0x3F3C, 0x0015, 0xA88F }; 
pascal Ptr		MFTopMem(void)						= { 0x3F3C, 0x0016, 0xA88F }; 
pascal long		MFFreeMem(void)						= { 0x3F3C, 0x0018, 0xA88F }; 
pascal Handle	MFTempNewHandle(long, OSErr *)		= { 0x3F3C, 0x001D, 0xA88F }; 
pascal void		MFTempHLock(Handle, OSErr *)		= { 0x3F3C, 0x001E, 0xA88F }; 
pascal void		MFTempHUnlock(Handle, OSErr *)		= { 0x3F3C, 0x001F, 0xA88F }; 
pascal void		MFTempDisposHandle(Handle, OSErr *)	= { 0x3F3C, 0x0020, 0xA88F }; 

#endif _MultiFinder_