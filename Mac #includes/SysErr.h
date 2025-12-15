
/*
 *  SysErr.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 *  These interfaces are based on material copyrighted
 *  by Apple Computer, Inc., 1985-1989.
 *
 */

#ifndef _SysErr_
#define _SysErr_

/* bombs */
enum {
	dsBusError = 1, 
	dsAddressErr, 
	dsIllInstErr, 
	dsZeroDivErr, 
	dsChkErr, 
	dsOvflowErr, 
	dsPrivErr, 
	dsTraceErr, 
	dsLineAErr, 
	dsLineFErr, 
	dsMiscErr, 
	dsCoreErr, 
	dsIrqErr, 
	dsIOCoreErr, 
	dsLoadErr, 
	dsFPErr, 
	dsNoPackErr, 
	dsNoPk1, 
	dsNoPk2, 
	dsNoPk3, 
	dsNoPk4, 
	dsNoPk5, 
	dsNoPk6, 
	dsNoPk7, 
	dsMemFullErr, 
	dsBadLaunch, 
	dsFSErr, 
	dsStknHeap, 
	dsReinsert = 30, 
	dsNotThe1, 
	negZcbFreeErr = 33, 
	dsGreeting = 40, 
	dsFinderErr, 
	shutDownAlert, 
	dsBadSlotInt = 51, 
	dsBadSANEopcode = 81, 
	menuPrgErr = 84, 
	dsMBarNFnd, 
	dsHMenuFindErr, 
	dsNoPatch = 98, 
	dsBadPatch, 
	dsSysErr = 32767
};

#endif _SysErr_