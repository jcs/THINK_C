
/*
 *  OSUtil.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 *  These interfaces are based on material copyrighted
 *  by Apple Computer, Inc., 1985-1989.
 *
 */

#ifndef	_OSUtil_
#define _OSUtil_

#ifndef	_MacTypes_
#include "MacTypes.h"
#endif

/*  result codes  */
enum {
	nmTypErr = -299,
	prInitErr = -88,
	prWrErr,
	clkWrErr,
	clkRdErr,
	seNoDB = -8,
	unimpErr = -4,
	corErr,
	vTypErr,
	qErr
};

/* queue types */
enum {
	vType = 1,
	ioQType,
	drvQType,
	evType,
	fsQType,
	siQType,
	dtQType,
	nmType
};

/* machine types */
enum { macXLMachine, macMachine };

/* trap types */
enum { OSTrap, ToolTrap };

/* serial port use */
enum { useFree, useATalk, useASync, useExtClk, useMIDI };

/* RelString result */
enum { sortsBefore = -1, sortsEqual, sortsAfter };

typedef	struct	
	{
	Byte		valid;
	Byte		aTalkA;
	Byte		aTalkB;
	Byte		config;
	int			portA;
	int			portB;
	long		alarm;
	int			font;
	int			kbdPrint;
	int			volClik;
	int			misc;
	} SysParmType,* SysPPtr ;

typedef	struct QElem
	{
	struct QElem *qLink;
	int			qType;
	char		qData[];
	} QElem, *QElemPtr;

typedef	struct QHdr
    {		
    int			qFlags;
    QElemPtr	qHead;
    QElemPtr	qTail;
    } QHdr,* QHdrPtr ;
	
typedef	struct	
	{
	int			year;
	int			month;
	int			day;
	int			hour;
	int			minute;
	int			second;
	int			dayOfWeek;
	} DateTimeRec ;


enum { false32b, true32b };


/*  access A5 from interrupt level (old way)  */
#define SetUpA5()		asm {	move.l	a5,-(sp)	\
								move.l	0x904,a5	}
#define RestoreA5()		asm {	move.l	(sp)+,a5	}

/*  access A5 from interrupt level (new way)  */
pascal long SetCurrentA5(void) = { 0x2E8D, 0x2A78, 0x0904 }; 
pascal long SetA5(long) = { 0x2F4D, 0x0004, 0x2A5F }; 


/* ---------- SysEnvirons ---------- */


typedef struct SysEnvRec {
	short			environsVersion;
	short			machineType;
	short			systemVersion;
	short			processor;
	Boolean			hasFPU;
	Boolean			hasColorQD;
	short			keyBoardType;
	short			atDrvrVersNum;
	short			sysVRefNum;
} SysEnvRec;

/*  machine types  */
enum {
	envXL = -2,
	envMac,
	envMachUnknown,
	env512KE,
	envMacPlus,
	envSE,
	envMacII,
	envMacIIx
};

/*  CPU types  */
enum {
	envCPUUnknown,
	env68000,
	env68010,
	env68020,
	env68030
};

/*  keyboard types  */
enum {
	envUnknownKbd,
	envMacKbd,
	envMacAndPad,
	envMacPlusKbd,
	envAExtendKbd,
	envStandADBKbd
};

/*  error codes  */
enum {
	envVersTooBig = -5502,
	envBadVers,
	envNotPresent
};


#define curSysEnvVers	1
#define envSelTooBig	envVersTooBig
#define envBadSel		envBadVers


/* ---------- Deferred Task Manager ---------- */


typedef struct DeferredTask {
	QElemPtr			qLink;
	short				qType;
	short				dtFlags;
	ProcPtr				dtAddr;
	long				dtParm;
	long				dtReserved;
} DeferredTask;


/* ---------- ShutDown Manager ---------- */


#define	sdOnPowerOff		1
#define	sdOnRestart			2
#define	sdOnUnmount			4
#define	sdOnDrivers			8
#define	sdRestartOrPower	(sdOnRestart+sdOnPowerOff)


/* ---------- Notification Manager ---------- */


typedef struct NMRec {
	QElemPtr			qLink;
	short				qType;
	short				nmFlags;
	long				nmPrivate;
	short				nmReserved;
	short				nmMark;
	Handle				nmSIcon;
	Handle				nmSound;
	StringPtr			nmStr;
	ProcPtr				nmResp;
	long				nmRefCon;
} NMRec;


/* ---------- */


/*  functions returning non-integral values  */
pascal SysPPtr GetSysPPtr();

/*  low-memory globals  */
extern int SysVersion : 0x15A;
extern SysParmType SysParam : 0x1F8;
extern long Time : 0x20C;


#endif _OSUtil_