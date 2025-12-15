
/*
 *  ScriptMgr.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 *  These interfaces are based on material copyrighted
 *  by Apple Computer, Inc., 1985-1989.
 *
 */

#ifndef _ScriptMgr_
#define _ScriptMgr_

#ifndef _OSUtil_
#include "OSUtil.h"
#endif


#define smgrVers		0x0210


/* Script interface identification numbers */

enum {
	smRoman,
	smJapanese,
	smChinese,
	smKorean,
	smArabic,
	smHebrew,
	smGreek,
	smRussian,
	smRSymbol,
	smDevanagari,
	smGurmukhi,
	smGujarati,
	smOriya,
	smBengali,
	smTamil,
	smTelugu,
	smKannada,
	smMalayalam,
	smSinhalese,
	smBurmese,
	smKhmer,
	smThai,
	smLaotian,
	smGeorgian,
	smArmenian,
	smMaldivian,
	smTibetan,
	smMongolian,
	smAmharic,
	smSlavic,
	smVietnamese,
	smSindhi,
	smUninterp
};

/* Language Codes */

enum {
	langEnglish,
	langFrench,
	langGerman,
	langItalian,
	langDutch,
	langSwedish,
	langSpanish,
	langDanish,
	langPortugese,
	langNorwegian,
	langHebrew,
	langJapanese,
	langArabic,
	langFinish,
	langGreek,
	langIcelandic,
	langMalta,
	langTurkish,
	langYugoslavian,
	langChinese,
	langUrdu,
	langHindi,
	langThai
};

/* Calendar Codes */

enum {
	calGregorian,
	calArabicCivil,
	calArabicLunar,
	calJapanese,
	calJewish,
	calCoptic
};

/* Integer Format Codes */

enum {
	intWestern,
	intArabic,
	intRoman,
	intJapanese,
	intEuropean
};
#define intOutputMask	0x8000


/* CharByte return values. */

enum {
	smFirstByte = -1,
	smSingleByte,
	smLastByte,
	smMiddleByte
};

/* CharType field masks */

#define smcTypeMask			0x000F
#define smcReserved			0x00F0
#define smcClassMask		0x0F00
#define smcReserved12		0x1000
#define smcRightMask		0x2000
#define smcUpperMask		0x4000
#define smcDoubleMask		0x8000

/* CharType character types. */

enum {
	smCharPunct,
	smCharAscii,
	smCharEuro = 7
};

/* CharType punctuation types. */

#define smPunctNormal        0x0000
#define smPunctNumber        0x0100
#define smPunctSymbol        0x0200
#define smPunctBlank		 0x0300

/* CharType directions. */

#define smCharLeft			 0x0000
#define smCharRight			 0x2000

/* CharType case modifiers. */

#define smCharLower          0x0000
#define smCharUpper          0x4000

/* CharType character size modifiers (1 or 2 bytes). */
	
#define smChar1byte          0x0000
#define smChar2byte          0x8000


/* Char2Pixel directions. */
enum {
	smRightCaret = -1,
	smLeftCaret,
	smHilite
};
   

/* Transliterate target types. */

enum {
	smTransAscii,
	smTransNative,
	smTransCase = 0xFF
};

/* Transliterate target modifiers. */

#define smTransLower         0x4000
#define smTransUpper         0x8000

/* Transliterate source masks. */

#define smMaskAscii          0x0001
#define smMaskNative         0x0002

	
/* Result values from GetEnvirons, SetEnvirons, GetScript and SetScript calls. */

enum {
	smBadScript = -2,
	smBadVerb,
	smNotInstalled
};

/* GetEnvirons/SetEnvirons verbs. */

enum {
	smVersion = 0,
	smMunged = 2,
	smEnabled = 4,
	smBidirect = 6,
	smFontForce = 8,
	smIntlForce = 10,
	smForced = 12,
	smDefault = 14,
	smPrint = 16,
	smSysScript = 18,
	smLastScript = 20,
	smKeyScript = 22,
	smSysRef = 24,
	smKeyCache = 26,
	smKeySwap = 28,
	smGenFlags = 30,
	smOverride = 32,
	smCharPortion = 34,
	smLastEVerb = smCharPortion
};
	

/* GetScript/SetScript verbs. */

enum {
	smScriptVersion = 0,
	smScriptMunged = 2,
	smScriptEnabled = 4,
	smScriptRight = 6,
	smScriptJust = 8,
	smScriptRedraw = 10,
	smScriptSysFond = 12,
	smScriptAppFond = 14,
	smScriptBundle = 16,
	smScriptNumber = 16,
	smScriptDate = 18,
	smScriptSort = 20,
	smScriptRsvd1 = 22,
	smScriptRsvd2 = 24,
	smScriptRsvd3 = 26,
	smScriptRsvd4 = 28,
	smScriptRsvd5 = 30,
	smScriptKeys = 32,
	smScriptIcon = 34,
	smScriptPrint = 36,
	smScriptTrap = 38,
	smScriptCreator = 40,
	smScriptFile = 42,
	smScriptName = 44,
	smLastSVerb = smScriptName
};
	
/* Bits in the smScriptFlags word */

enum {
	smsfIntellCP,
	smsfSingByte,
	smsfNatCase,
	smsfContext,
	smsfNoForceFont,
	smsfB0Digits,
	smsfForms = 13,
	smsfLigatures,
	smsfReverse
};

/* Bits in the smGenFlags long */

enum {
	smfDualCaret = 30,
	smfShowIcon
};

/* Roman script constants */

#define romanVers			0x0101
#define romanSysFond		0x3FFF
#define romanAppFond		3
#define romanFlags			0x0007

/* Script Manager font equates. */

#define smFondStart			0x4000
#define smFondEnd			0xC000


/* Character Set Extensions */

enum {
	diaeresisUprY = 0xD9,
	fraction,
	intlCurrency,
	leftSingGuillemet,
	rightSingGuillemet,
	fiLigature,
	flLigature,
	dblDagger,
	centeredDot,
	baseSingQuote,
	baseDblQuote,
	perThousand,
	circumflexUprA,
	circumflexUprE,
	acuteUprA,
	diaeresisUprE,
	graveUprE,
	acuteUprI,
	circumflexUprI,
	diaeresisUprI,
	graveUprI,
	acuteUprO,
	circumflexUprO,
	appleLogo,
	graveUprO,
	acuteUprU,
	circumflexUprU,
	graveUprU,
	dotlessLwrI,
	circumflex,
	tilde,
	macron,
	breve,
	overDot,
	ring,
	cedilla,
	doubleAcute,
	ogonek,
	hachek
};

/* String2Date status values */

#define longDateFound		1
#define leftOverChars		2
#define sepNotIntlSep		4
#define fieldOrderNotIntl	8
#define extraneousStrings	16
#define tooManySeps			32
#define sepNotConsistent	64

#define fatalDateTime		0x8000
#define tokenErr			0x8100
#define cantReadUtilities	0x8200
#define dateTimeNotFound	0x8400
#define dateTimeInvalid		0x8800

/* TokenType values */

#define tokenIntl 4
enum {
	tokenEmpty = -1,
	tokenUnknown,
	tokenWhite,
	tokenLeftLit,
	tokenRightLit,
	tokenAlpha,
	tokenNumeric,
	tokenNewLine,
	tokenLeftComment,
	tokenRightComment,
	tokenLiteral,
	tokenEscape,
	tokenAltNum,
	tokenRealNum,
	tokenAltReal,
	tokenReserve1,
	tokenReserve2,
	tokenLeftParen,
	tokenRightParen,
	tokenLeftBracket,
	tokenRightBracket,
	tokenLeftCurly,
	tokenRightCurly,
	tokenLeftEnclose,
	tokenRightEnclose,
	tokenPlus,
	tokenMinus,
	tokenAsterisk,
	tokenDivide,
	tokenPlusMinus,
	tokenSlash,
	tokenBackSlash,
	tokenLess,
	tokenGreat,
	tokenEqual,
	tokenLessEqual2,
	tokenLessEqual1,
	tokenGreatEqual2,
	tokenGreatEqual1,
	token2Equal,
	tokenColonEqual,
	tokenNotEqual,
	tokenLessGreat,
	tokenExclamEqual,
	tokenExclam,
	tokenTilda,
	tokenComma,
	tokenPeriod,
	tokenLeft2Quote,
	tokenRight2Quote,
	tokenLeft1Quote,
	tokenRight1Quote,
	token2Quote,
	token1Quote,
	tokenSemicolon,
	tokenPercent,
	tokenCarat,
	tokenUnderline,
	tokenAmpersand,
	tokenAtSign,
	tokenBar,
	tokenQuestion,
	tokenPi,
	tokenRoot,
	tokenSigma,
	tokenIntegral,
	tokenMicro,
	tokenCapPi,
	tokenInfinity,
	tokenColon,
	tokenHash,
	tokenDollar,
	tokenNoBreakSpace,
	tokenNil = 127
};
#define delimPad		(-2)

/* the NumberParts indices */

enum {
	tokLeftQuote = 1,
	tokRightQuote,
	tokLeadPlacer,
	tokLeader,
	tokNonLeader,
	tokZeroLead,
	tokPercent,
	tokPlusSign,
	tokMinusSign,
	tokThousands,
	tokSeparator = 12,
	tokEscape,
	tokDecPoint,
	tokEPlus,
	tokEMinus,
	tokMaxSymbols = 31
};
#define curNumberPartsVersion	1

/* Date equates */

#define smallDateBit		31
#define validDateFields		(-1)
#define maxDateField		10
#define eraMask				0x0001
#define yearMask			0x0002
#define monthMask			0x0004
#define dayMask				0x0008
#define hourMask			0x0010
#define minuteMask			0x0020
#define secondMask			0x0040
#define dayOfWeekMask		0x0080
#define dayOfYearMask		0x0100
#define weekOfYearMask		0x0200
#define pmMask				0x0400
#define dateStdMask			0x007F
#define fVNumber			0


typedef enum {
	tokenOK,
	tokenOverflow,
	stringOverflow,
	badDelim,
	badEnding,
	crash
} TokenResults;

typedef enum {
	eraField,
	yearField,
	monthField,
	dayField,
	hourField,
	minuteField,
	secondField,
	dayOfWeekField,
	dayOfYearField,
	weekOfYearField,
	pmField,
	res1Field,
	res2Field,
	res3Field
} LongDateField;

typedef enum {
	smBreakWord,
	smBreakChar,
	smBreakOverflow
} StyledLineBreakCode;

typedef enum {
	fPositive,
	fNegative,
	fZero
} FormatClass;

typedef enum {
	toggleUndefined,
	toggleOk,
	toggleBadField,
	toggleBadDelta,
	toggleBadChar,
	toggleUnknown,
	toggleBadNum,
	toggleErr3,
	toggleErr4,
	toggleErr5
} ToggleResults;

typedef enum {
	fFormatOK,
	fBestGuess,
	fOutOfSynch,
	fSpuriousChars,
	fMissingDelimiter,
	fExtraDecimal,
	fMissingLiteral,
	fExtraExp,
	fFormatOverflow,
	fFormStrIsNAN,
	fBadPartsTable,
	fExtraPercent,
	fExtraSeparator,
	fEmptyFormatString
} FormatResultType;

typedef char CharByteTable[256];

typedef struct BreakTable {
	char		charTypes[256];
	short		tripleLength;
	short		triples[1];
} BreakTable, *BreakTablePtr;

typedef struct OffPair {
	short		offFirst;
	short		offSecond;
} OffPair, OffsetTable[3];


/* Bundle declarations */

typedef struct ItlcRecord {
	short		itlcSystem;
	short		itlcReserved;
	char		itlcFontForce;
	char		itlcIntlForce;
	char		itlcOldKybd;
	char		itlcFlags;
	char		itlcReserved2[40];
} ItlcRecord;

typedef struct ItlbRecord {
	short		itlbNumber;
	short		itlbDate;
	short		itlbSort;
	short		itlbReserved1;
	short		itlbReserved2;
	short		itlbReserved3;
	short		itlbLang;
	char		itlbNumRep;
	char		itlbDateRep;
	short		itlbKeys;
	short		itlbIcon;
} ItlbRecord;

typedef struct MachineLocation {
	Fract		latitude;
	Fract		longitude;
	union {
		char		dlsDelta;
		long		gmtDelta;
	}			gmtFlags;
} MachineLocation;

typedef short String2DateStatus;
typedef short TokenType, DelimType[2], CommentType[4];

typedef struct TokenRec {
	TokenType	theToken;
	Ptr			position;
	long		length;
	StringPtr	stringPosition;
} TokenRec, *TokenRecPtr;

typedef struct TokenBlock {
	Ptr			source;
	long		sourceLength;
	Ptr			tokenList;
	long		tokenLength;
	long		tokenCount;
	Ptr			stringList;
	long		stringLength;
	long		stringCount;
	Boolean		doString;
	Boolean		doAppend;
	Boolean		doAlphanumeric;
	Boolean		doNest;
	TokenType	leftDelims[2];
	TokenType	rightDelims[2];
	TokenType	leftComment[4];
	TokenType	rightComment[4];
	TokenType	escapeCode;
	TokenType	decimalCode;
	Handle 		itlResource;
	long		reserved[8];
} TokenBlock, *TokenBlockPtr;

typedef struct UntokenTable {
	short		len;
	short		lastToken;
	short		index[256];
} UntokenTable, *UntokenTablePtr, **UntokenTableHandle;

typedef struct DateCacheRecord {
	short		hidden[256];
} DateCacheRecord, *DateCachePtr;

typedef struct { long comp[2]; } LongDateTime;

typedef union LongDateCvt {
	LongDateTime c;
	struct {
		long		lHigh;
		long		lLow;
	}			hl;
} LongDateCvt;

typedef union LongDateRec {
	struct {
		short		era;
		short		year;
		short		month;
		short		day;
		short		hour;
		short		minute;
		short		second;
		short		dayOfWeek;
		short		dayOfYear;
		short		weekOfYear;
		short		pm;
		short		res1;
		short		res2;
		short		res3;
	}			ld;
	short		list[14];
	struct {
		short		eraAlt;
		DateTimeRec	oldDate;
	}			od;
} LongDateRec;

typedef char DateDelta;

typedef struct TogglePB {
	long		togFlags;
	ResType		amChars;
	ResType		pmChars;
	long		reserved[4];
}TogglePB;

typedef short FormatOrder[1];
typedef FormatOrder *FormatOrderPtr;
typedef short FormatStatus;

typedef union WideChar {
	char		a[2];
	short		b;
} WideChar;

typedef struct WideCharArr {
	short		size;
	WideChar	data[10];
} WideCharArr;

typedef struct NumFormatString {
	char		fLength;
	char		fVersion;
	char		data[254];
} NumFormatString;

typedef struct Itl4Rec {
	short		flags;
	long		resourceType;
	short		resourceNum;
	short		version;
	long		resHeader1;
	long		resHeader2;
	short		numTables;
	long		mapOffset;
	long		strOffset;
	long		fetchOffset;
	long		unTokenOffset;
	long		defPartsOffset;
	long		resOffset6;
	long		resOffset7;
	long		resOffset8;
} Itl4Rec, *Itl4Ptr, **Itl4Handle;

typedef struct NumberParts {
	short		version;
	WideChar	data[31];
	WideCharArr pePlus;
	WideCharArr peMinus;
	WideCharArr peMinusPlus;
	WideCharArr altNumTable;
	char		reserved[20];
} NumberParts, *NumberPartsPtr;

typedef struct FVector {
	short		start;
	short		length;
} FVector, TripleInt[3];

typedef struct ScriptRunStatus {
	short		script;
	short		variant;
} ScriptRunStatus;


/*  Script Manager calls  */

pascal short FontScript(void)			= { 0x2F3C, 0x8200, 0x0000, 0xA8B5 }; 
pascal short IntlScript(void)			= { 0x2F3C, 0x8200, 0x0002, 0xA8B5 }; 
pascal void KeyScript(short)			= { 0x2F3C, 0x8002, 0x0004, 0xA8B5 }; 
pascal short Font2Script(short)			= { 0x2F3C, 0x8202, 0x0006, 0xA8B5 }; 
pascal long GetEnvirons(short)			= { 0x2F3C, 0x8402, 0x0008, 0xA8B5 }; 
pascal OSErr SetEnvirons(short, long)	= { 0x2F3C, 0x8206, 0x000A, 0xA8B5 }; 
pascal long GetScript(short, short)		= { 0x2F3C, 0x8404, 0x000C, 0xA8B5 }; 
pascal OSErr SetScript(short, short, long)
										= { 0x2F3C, 0x8208, 0x000E, 0xA8B5 }; 
pascal short CharByte(Ptr, short)		= { 0x2F3C, 0x8206, 0x0010, 0xA8B5 }; 
pascal short CharType(Ptr, short)		= { 0x2F3C, 0x8206, 0x0012, 0xA8B5 }; 
pascal short Pixel2Char(Ptr, short, short, short, Boolean *)
										= { 0x2F3C, 0x820E, 0x0014, 0xA8B5 }; 
pascal short Char2Pixel(Ptr, short, short, short, short)
										= { 0x2F3C, 0x820C, 0x0016, 0xA8B5 }; 
pascal OSErr Transliterate(Handle, Handle, short, long)
										= { 0x2F3C, 0x820E, 0x0018, 0xA8B5 }; 
pascal void FindWord(Ptr, short, short, Boolean, BreakTablePtr, OffsetTable)
										= { 0x2F3C, 0x8012, 0x001A, 0xA8B5 }; 
pascal void HiliteText(Ptr, short, short, short, OffsetTable)
										= { 0x2F3C, 0x800E, 0x001C, 0xA8B5 }; 
pascal void DrawJust(Ptr, short, short) = { 0x2F3C, 0x8008, 0x001E, 0xA8B5 }; 
pascal void MeasureJust(Ptr, short, short, Ptr)
										= { 0x2F3C, 0x800C, 0x0020, 0xA8B5 }; 
pascal Boolean ParseTable(CharByteTable)= { 0x2F3C, 0x8204, 0x0022, 0xA8B5 }; 
pascal Fixed PortionText(Ptr, long)		= { 0x2F3C, 0x8408, 0x0024, 0xA8B5 }; 
pascal long /*ScriptRunStatus*/ FindScriptRun(Ptr, long, long *)
										= { 0x2F3C, 0x820C, 0x0026, 0xA8B5 }; 
pascal long VisibleLength(Ptr, long)	= { 0x2F3C, 0x8408, 0x0028, 0xA8B5 }; 
pascal StyledLineBreakCode StyledLineBreak(Ptr, long, long, long, long, Fixed *, long *)
										= { 0x2F3C, 0x821C, 0xFFFE, 0xA8B5 }; 
pascal void GetFormatOrder(FormatOrderPtr, short, short, Boolean, Ptr, Ptr)
										= { 0x2F3C, 0x8012, 0xFFFC, 0xA8B5 }; 
pascal TokenResults IntlTokenize(TokenBlockPtr)
										= { 0x2F3C, 0x8204, 0xFFFA, 0xA8B5 }; 
pascal OSErr InitDateCache(DateCachePtr)= { 0x2F3C, 0x8204, 0xFFF8, 0xA8B5 }; 
pascal String2DateStatus String2Date(Ptr, long, DateCachePtr, long *, LongDateRec *)
										= { 0x2F3C, 0x8214, 0xFFF6, 0xA8B5 }; 
pascal String2DateStatus String2Time(Ptr, long, DateCachePtr, long *, LongDateRec *)
										= { 0x2F3C, 0x8214, 0xFFF4, 0xA8B5 }; 
pascal void LongDate2Secs(LongDateRec *, LongDateTime *)
										= { 0x2F3C, 0x8008, 0xFFF2, 0xA8B5 }; 
pascal void LongSecs2Date(LongDateTime *, LongDateRec *)
										= { 0x2F3C, 0x8008, 0xFFF0, 0xA8B5 }; 
pascal ToggleResults ToggleDate(LongDateTime *, LongDateField, DateDelta, short, TogglePB *)
										= { 0x2F3C, 0x820E, 0xFFEE, 0xA8B5 }; 
pascal FormatStatus Str2Format(StringPtr, NumberParts *, NumFormatString *)
										= { 0x2F3C, 0x820C, 0xFFEC, 0xA8B5 }; 
pascal FormatStatus Format2Str(NumFormatString *, NumberParts *, StringPtr, TripleInt *)
										= { 0x2F3C, 0x8210, 0xFFEA, 0xA8B5 }; 
pascal FormatStatus FormatX2Str(double *, NumFormatString *, NumberParts *, StringPtr)
										= { 0x2F3C, 0x8210, 0xFFE8, 0xA8B5 }; 
pascal FormatStatus FormatStr2X(StringPtr, NumFormatString *, NumberParts *, double *)
										= { 0x2F3C, 0x8210, 0xFFE6, 0xA8B5 }; 
pascal short ValidDate(LongDateRec *, long, LongDateTime *)
										= { 0x2F3C, 0x8204, 0xFFE4, 0xA8B5 }; 


#endif _ScriptMgr_