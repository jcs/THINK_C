
/*
 *  SlotMgr.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 *  These interfaces are based on material copyrighted
 *  by Apple Computer, Inc., 1985-1989.
 *
 */

#ifndef _SlotMgr_
#define _SlotMgr_

#ifndef _MacTypes_
#include "MacTypes.h"
#endif

#ifndef _OSUtil_
#include "OSUtil.h"
#endif


				/* StatusFlags constants */
#define fCardIsChanged	1
#define fCkForSame		0
#define fCkForNext		1
#define fWarmStart		2

				/* State constants */
enum {
	stateNil,
	stateSDMInit,
	statePRAMInit,
	statePInit,
	stateSInit
};


				/* DCE extension for slots */
				
typedef struct AuxDCE {
	Ptr				dCtlDriver;				/*  original DCE  */
	short			dCtlFlags;
	QHdr			dCtlQHdr;
	long			dCtlPosition;
	Handle			dCtlStorage;
	short			dCtlRefNum;
	long			dCtlCurTicks;
	struct GrafPort	*dCtlWindow;
	short			dCtlDelay;
	short			dCtlEMask;
	short			dCtlMenu;
	unsigned char	dCtlSlot;				/*  new fields  */
	unsigned char	dCtlSlotId;
	long			dCtlDevBase;
	Ptr				dCtlOwner;
	unsigned char	dCtlExtDev;
	unsigned char	fillByte;
} AuxDCE,*AuxDCEPtr,**AuxDCEHandle;


				/*  PBs for opening slot devices  */

typedef struct SlotDevParam {
	struct QElem	*qLink;
	short			qType;
	short			ioTrap;
	Ptr				ioCmdAddr;
	ProcPtr			ioCompletion;
	OsErr			ioResult;
	StringPtr		ioNamePtr;
	short			ioVRefNum;
	short			ioRefNum;
	char			ioVersNum;
	char			ioPermssn;
	Ptr				ioMix;
	short			ioFlags;
	char			ioSlot;
	char			ioID;
} SlotDevParam;


typedef struct MultiDevParam {
	struct QElem	*qLink;
	short			qType;
	short			ioTrap;
	Ptr				ioCmdAddr;
	ProcPtr			ioCompletion;
	OsErr			ioResult;
	StringPtr		ioNamePtr;
	short			ioVRefNum;
	short			ioRefNum;
	char			ioVersNum;
	char			ioPermssn;
	Ptr				ioMix;
	short			ioFlags;
	Ptr				ioSEBlkPtr;
} MultiDevParam;


				/* Device Manager Slot Support */

typedef struct SlotIntQElement{
	Ptr				sqLink;
	short			sqType;
	short			sqPrio;
	ProcPtr			sqAddr;
	long			sqParm;
} SlotIntQElement, *SQElemPtr;
				  

				/* Slot Declaration Manager */

typedef struct SpBlock{
	long			spResult;
	Ptr				spsPointer;
	long			spSize;
	long			spOffsetData;
	Ptr				spIOFileName;
	Ptr				spsExecPBlk;
	Ptr				spStackPtr;
	long			spMisc;
	long			spReserved;
	short			spIOReserved;
	short			spRefNum;
	short			spCategory;
	short			spCType;
	short			spDrvrSW;
	short			spDrvrHW;
	char			spTBMask;
	char	  		spSlot;
	char			spID;
	char			spExtDev;
	char			spHwDev;
	char			spByteLanes;
	char			spFlags;
	char			spKey;
} SpBlock, *SpBlockPtr;

typedef struct SInfoRecord{
	Ptr				siDirPtr;
	short			siInitStatusA;
	short			siInitStatusV;
	char			siState;
	char			siCPUByteLanes;
	char			siTopOfROM;
	char			siStatusFlags;
	short			siTOConst;
	char			siReserved[2];
} SInfoRecord, *SInfoRecPtr;


typedef struct SDMRecord{
	ProcPtr			sdBEVSave;
	ProcPtr			sdBusErrProc;
	ProcPtr			sdErrorEntry;
	long			sdReserved;
} SDMRecord;
			  

typedef struct FHeaderRec{
	long			fhDirOffset;
	long			fhLength;
	long			fhCRC;
	char			fhROMRev;
	char			fhFormat;
	long			fhTstPat;
	short			fhReserved;
	char			fhByteLanes;
} FHeaderRec, *FHeaderRecPtr;


typedef struct SEBlock{
	char			seSlot;
	char			sesRsrcId;
	short			seStatus;
	char			seFlags;
	char			seFiller0;
	char			seFiller1;
	char			seFiller2;
	long			seResult;
	long			seIOFileName;
	char			seDevice;
	char			sePartition;
	char			seOSType;
	char			seReserved;
	char			seRefNum;
	char			seNumDevices;
	char			seBootState;
} SEBlock;

	
/*  error codes  */

enum {
	slotNumErr = -360,
	smRecNotFnd = -351,
	smSRTOvrFlErr,
	smNoGoodOpens,
	smOffsetErr,
	smByteLanesErr,
	smBadsPtrErr,
	smsGetDrvrErr,
	smNoMoresRsrcs,
	smDisDrvrNamErr,
	smGetDrvrNamErr,
	smCkStatusErr,
	smBlkMoveErr,
	smNewPErr,
	smSelOOBErr,
	smSlotOOBErr,
	smNilsBlockErr,
	smsPointerNil,
	smCPUErr,
	smCodeRevErr,
	smReservedErr,
	smBadsList,
	smBadRefId,
	smBusErrTO = -320,
	smBadBoardId,
	smNoJmpTbl,
	smIntTblVErr,
	smIntStatVErr,
	smNoBoardId,
	smGetPRErr,
	smNoBoardsRsrc,
	smDisposePErr,
	smFHBlkDispErr,
	smFHBlockRdErr,
	smBLFieldBad,
	smUnExBusErr,
	smResrvErr,
	smNosInfoArray,
	smLWTstBad,
	smNoDir,
	smRevisionErr,
	smFormatErr,
	smCRCFail,
	smEmptySlot,
	smPriInitErr = -293,
	smPRAMInitErr,
	smSRTInitErr,
	smSDMInitErr,
	siInitSDTblErr = 1,
	siInitVBLQsErr,
	siInitSPTblErr,
	sdmJTInitErr = 10,
	sdmInitErr,
	sdmSRTInitErr,
	sdmPRAMInitErr,
	sdmPriInitErr
};
#define svTempDisable	(-32768)
#define svDisabled		(-32640)


/*  SlotManager calls  */

pascal OSErr SReadByte(SpBlockPtr)			= { 0x205F, 0x7000, 0xA06E, 0x3E80 }; 
pascal OSErr SReadWord(SpBlockPtr)			= { 0x205F, 0x7001, 0xA06E, 0x3E80 }; 
pascal OSErr SReadLong(SpBlockPtr)			= { 0x205F, 0x7002, 0xA06E, 0x3E80 }; 
pascal OSErr SGetCString(SpBlockPtr)		= { 0x205F, 0x7003, 0xA06E, 0x3E80 }; 
pascal OSErr SGetBlock(SpBlockPtr)			= { 0x205F, 0x7005, 0xA06E, 0x3E80 }; 
pascal OSErr SFindStruct(SpBlockPtr)		= { 0x205F, 0x7006, 0xA06E, 0x3E80 }; 
pascal OSErr SReadStruct(SpBlockPtr)		= { 0x205F, 0x7007, 0xA06E, 0x3E80 }; 
pascal OSErr SReadInfo(SpBlockPtr)			= { 0x205F, 0x7010, 0xA06E, 0x3E80 }; 
pascal OSErr SReadPRAMRec(SpBlockPtr)		= { 0x205F, 0x7011, 0xA06E, 0x3E80 }; 
pascal OSErr SPutPRAMRec(SpBlockPtr)		= { 0x205F, 0x7012, 0xA06E, 0x3E80 }; 
pascal OSErr SReadFHeader(SpBlockPtr)		= { 0x205F, 0x7013, 0xA06E, 0x3E80 }; 
pascal OSErr SNextSRsrc(SpBlockPtr)			= { 0x205F, 0x7014, 0xA06E, 0x3E80 }; 
pascal OSErr SNextTypeSRsrc(SpBlockPtr)		= { 0x205F, 0x7015, 0xA06E, 0x3E80 }; 
pascal OSErr SRsrcInfo(SpBlockPtr)			= { 0x205F, 0x7016, 0xA06E, 0x3E80 }; 
pascal OSErr SCkCardStat(SpBlockPtr)		= { 0x205F, 0x7018, 0xA06E, 0x3E80 }; 
pascal OSErr SReadDrvrName(SpBlockPtr)		= { 0x205F, 0x7019, 0xA06E, 0x3E80 }; 
pascal OSErr SFindDevBase(SpBlockPtr)		= { 0x205F, 0x701B, 0xA06E, 0x3E80 }; 
pascal OSErr SFindBigDevBase(SpBlockPtr)	= { 0x205F, 0x701C, 0xA06E, 0x3E80 }; 
pascal OSErr InitSDeclMgr(SpBlockPtr)		= { 0x205F, 0x7020, 0xA06E, 0x3E80 }; 
pascal OSErr SPrimaryInit(SpBlockPtr)		= { 0x205F, 0x7021, 0xA06E, 0x3E80 }; 
pascal OSErr SCardChanged(SpBlockPtr)		= { 0x205F, 0x7022, 0xA06E, 0x3E80 }; 
pascal OSErr SExec(SpBlockPtr)				= { 0x205F, 0x7023, 0xA06E, 0x3E80 }; 
pascal OSErr SOffsetData(SpBlockPtr)		= { 0x205F, 0x7024, 0xA06E, 0x3E80 }; 
pascal OSErr SInitPRAMRecs(SpBlockPtr)		= { 0x205F, 0x7025, 0xA06E, 0x3E80 }; 
pascal OSErr SReadPBSize(SpBlockPtr)		= { 0x205F, 0x7026, 0xA06E, 0x3E80 }; 
pascal OSErr SCalcStep(SpBlockPtr)			= { 0x205F, 0x7028, 0xA06E, 0x3E80 }; 
pascal OSErr SInitSRsrcTable(SpBlockPtr)	= { 0x205F, 0x7029, 0xA06E, 0x3E80 }; 
pascal OSErr SSearchSRT(SpBlockPtr)			= { 0x205F, 0x702A, 0xA06E, 0x3E80 }; 
pascal OSErr SUpdateSRT(SpBlockPtr)			= { 0x205F, 0x702B, 0xA06E, 0x3E80 }; 
pascal OSErr SCalcSPointer(SpBlockPtr)		= { 0x205F, 0x702C, 0xA06E, 0x3E80 }; 
pascal OSErr SGetDriver(SpBlockPtr)			= { 0x205F, 0x702D, 0xA06E, 0x3E80 }; 
pascal OSErr SPtrToSlot(SpBlockPtr)			= { 0x205F, 0x702E, 0xA06E, 0x3E80 }; 
pascal OSErr SFindSInfoRecPtr(SpBlockPtr)	= { 0x205F, 0x702F, 0xA06E, 0x3E80 }; 
pascal OSErr SFindSRsrcPtr(SpBlockPtr)		= { 0x205F, 0x7030, 0xA06E, 0x3E80 }; 
pascal OSErr SDeleteSRTRec(SpBlockPtr)		= { 0x205F, 0x7031, 0xA06E, 0x3E80 }; 

/* synonyms */
#define SGetcString			SGetCString
#define SNextsRsrc			SNextSRsrc
#define SNextTypesRsrc		SNextTypeSRsrc
#define SInitsRsrcTable		SInitSRsrcTable
#define SCalcsPointer		SCalcSPointer
#define SFindsInfoRecPtr	SFindSInfoRecPtr
#define SFindsRsrcPtr		SFindSRsrcPtr


#endif _SlotMgr_