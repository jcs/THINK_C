
/*
 *  Video.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 *  These interfaces are based on material copyrighted
 *  by Apple Computer, Inc., 1985-1989.
 *
 */

#ifndef _Video_
#define _Video_

#ifndef _Color_
#include "Color.h"
#endif

enum {
	mBaseOffset = 1,
	mRowBytes,
	mBounds,
	mVersion,
	mHRes,
	mVRes,
	mPixelType,
	mPixelSize,
	mCmpCount,
	mCmpSize,
	mPlaneBytes,
	mVertRefRate = 14
};

enum {
	mVidParams = 1,
	mTable,
	mPageCnt,
	mDevType
};

enum {
	oneBitMode = 128,
	twoBitMode,
	fourBitMode,
	eightBitMode
};

enum {
	cscReset,
	cscSetMode = 2,
	cscSetEntries,
	cscGrayPage = 5,
	cscSetGray
};

enum {
	cscGetMode = 2,
	cscGetEntries,
	cscGetPageCnt,
	cscGetPageBase
};

typedef struct VPBlock {
	long		vpBaseOffset;
	short		vpRowBytes;
	Rect		vpBounds;
	short		vpVersion;
	short		vpPackType;
	long		vpPackSize;
	long		vpHRes;
	long		vpVRes;
	short		vpPixelType;
	short		vpPixelSize;
	short		vpCmpCount;
	short		vpCmpSize;
	long		vpPlaneBytes;
} VPBlock, *VPBlockPtr;

typedef struct VDEntryRecord {
	Ptr			csTable;
} VDEntryRecord, *VDEntRecPtr;

typedef struct VDGrayRecord {
	Boolean		csMode;
} VDGrayRecord, *VDGrayPtr;

typedef struct VDSetEntryRecord {
	ColorSpec	*csTable;
	short		csStart;
	short		csCount;
} VDSetEntryRecord, *VDSetEntryPtr;

typedef struct VDPageInfo {
	short		csMode;
	long		csData;
	short		csPage;
	Ptr			csBaseAddr;
} VDPageInfo, *VDPgInfoPtr;

typedef struct VDSizeInfo {
	short		csHSize;
	short		csHPos;
	short		csVSize;
	short		csVPos;
} VDSizeInfo, *VDSzInfoPtr;

typedef struct VDSettings {
	short		csParamCnt;
	short		csBrightMax;
	short		csBrightDef;
	short		csBrightVal;
	short		csCntrstMax;
	short		csCntrstDef;
	short		csCntrstVal;
	short		csTintMax;
	short		csTintDef;
	short		csTintVal;
	short		csHueMax;
	short		csHueDef;
	short		csHueVal;
	short		csHorizDef;
	short		csHorizVal;
	short		csHorizMax;
	short		csVertDef;
	short		csVertVal;
	short		csVertMax;
} VDSettings, *VDSettingsPtr;

#endif _Video_