/***************************************************************************

	Standard Apple Numeric Environment (SANE) interface for LightspeedCª.
	
	(C) Copyright 1986 THINK Technologies, Inc.  All rights reserved.
	
****************************************************************************/

#ifndef _saneh_
#define _saneh_


typedef enum {TONEAREST, UPWARD, DOWNWARD, TOWARDZERO} rounddir;
typedef enum {EXTPRECISION, DBLPRECISION, FLOATPRECISION} roundpre;
typedef enum {GREATERTHAN, LESSTHAN, EQUALTO, UNORDERED} relop;
typedef enum {	INVALID		=1,
				UNDERFLOW	=2,
				OVERFLOW	=4,
				DIVBYZERO	=8,
				INEXACT		=16
} exception;
typedef enum {SNAN, QNAN, INFINITE, ZERONUM, NORMALNUM, DENORMALNUM}numclass;
typedef enum {	FLOATDECIMAL	= 0,
				FIXEDDECIMAL	= 1,
				SIGDIGLEN		= 20,
				DECSTROUTLEN	= 80 } ;

typedef struct
	{
	short sgn; /* char */
	short	 exp;
	struct
		{
		unsigned char length;  /* was char sig[22] */
		char text[21];
	}sig;
} Decimal;
	
typedef struct
	{
	char style;
	short digits;
	} DecForm;
	

typedef int		Environment ;

typedef	enum {										/* Operation code masks	*/
				FOADD		= (int) 0x0000,			/* add					*/
				FOSUB		= (int) 0x0002,			/* subtract				*/
				FOMUL		= (int) 0x0004,			/* multiply				*/
				FODIV		= (int) 0x0006,			/* divide				*/
				FOCMP		= (int) 0x0008,			/* compare no exception	*/
				FOCPX		= (int) 0x000A,			/* compare, exception	*/
				FOREM		= (int) 0x000C,			/* remainder			*/
				FOZ2X		= (int) 0x000E,			/* convert to extended	*/
				F0X2Z		= (int) 0x0010,			/* convrt from extended	*/
				FOSQRT		= (int) 0x0012,			/* square root			*/
				FORTI		= (int) 0x0014,			/* round to integral	*/
				FOTTI		= (int) 0x0016,			/* truncate to integral	*/
				FOSCALB		= (int) 0x0018,			/* binary scale			*/
				FOLOGB		= (int) 0x001A,			/* binary log			*/
				FOCLASS		= (int) 0x001C,			/* classify				*/
				
				FOSETENV	= (int) 0x0001,			/* set environment		*/
				FOGETENV	= (int) 0x0003,			/* get environment		*/
				FOSETHV		= (int) 0x0005,			/* set halt vector		*/
				FOGETHV		= (int) 0x0007,			/* get halt vector		*/
				FOD2B		= (int) 0x0009,			/* cvt dec to bin		*/
				FOB2D		= (int) 0x000B,			/* cvt bin to dec		*/
				FONEG		= (int) 0x000D,			/* negate				*/
				FOABS		= (int) 0x000F,			/* absolute				*/
				FOCPYSGN	= (int) 0x0011,			/* copy sign			*/
				FONEXT		= (int) 0x0013,			/* next-after			*/
				FOSETXCP	= (int) 0x0015,			/* set exception		*/
				FOPROCENTRY	= (int) 0x0017,			/* procedure entry		*/
				FOPROCEXIT	= (int) 0x0019,			/* procedure exit		*/
				FOTESTXCP	= (int) 0x001B,			/* test exception		*/
				_UNUSED__	= (int) 0x0100
			  } Operation_code_masks;
			  
typedef enum  {										/* Operand mask formats	*/
				FFEXT		= (int) 0x0000,			/* extended	80 bit 		*/
				FFDBL		= (int) 0x0800,			/* double	64 bit		*/
				FFSGL		= (int) 0x1000,			/* single	32 bit		*/
				FFINT		= (int) 0x2000,			/* integer 	16 bit		*/
				FFLNG		= (int) 0x2800,			/* long int	32 bit		*/
				FFCOMP		= (int) 0x3000			/* comp		64 bit		*/
			  } Operand_format_masks;
			  
typedef	enum  {										/* Precision code masks	*/
				FCEXT		= (int) 0x0000,			/* extended				*/
				FCDBL		= (int) 0x4000,			/* double				*/
				FCSGL		= (int) 0x8000			/* single				*/
			  } Precision_code_masks;
			  
typedef enum  {										/* Bit indexes			*/
				FBINVALID	= (int) 0x0000,			/* invalid operation	*/
				FBUFLOW		= (int) 0x0001,			/* underflow			*/
				FBOFLOW		= (int) 0x0002,			/* overflow				*/
				FBDIVZER	= (int) 0x0003,			/* division by zero		*/
				FBINEXACT	= (int) 0x0004,			/* inexact				*/
				FBRNDLO		= (int) 0x0005,			/* low bit rounding 	*/
				FBRNDHI		= (int) 0x0006,			/* high bit rounding	*/
				FBLSTRND	= (int) 0x0007,			/* last round bit		*/
				FBDBL		= (int) 0x0005,			/* dbl precision cntrl	*/
				FBSGL		= (int) 0x0006			/* sgl precision cntrl	*/
			  } Bit_indexes;
			  
typedef	enum {										/* Elementary masks		*/
				FOLNX		= (int) 0x0000,			/* base-e log			*/
				FOLOG2X		= (int) 0x0002,			/* base-2 log			*/
				FOLN1X		= (int) 0x0004,			/* ln (1 + x )			*/
				FOLOG1X		= (int) 0x0006,			/* log2( 1 + x )		*/
				FOEXPX		= (int) 0x0008,			/* base-e exponential	*/
				FOEXP2X		= (int) 0x000A,			/* base-2 exponential	*/
				FOEXP1X		= (int) 0x000C,			/* exp( x ) - 1			*/
				FOEXP21X	= (int) 0x000E,			/* exp2( x ) - 1		*/
				FOPWRI		= (int) 0x8010,			/* integer exp			*/
				FOPWRY		= (int) 0x8012,			/* general exp			*/
				FOCOMPOUND	= (int) 0xC014,			/* compound				*/
				FOANNUITY	= (int) 0xC016,			/* annuity				*/
				FOSINX		= (int) 0x0018,			/* sine					*/
				FOCOSX		= (int) 0x001A,			/* cosine				*/
				FOTANX		= (int) 0x001C,			/* tangent				*/
				FOATANX		= (int) 0x001E,			/* arctangent			*/
				FORAND		= (int) 0x0020			/* random number		*/
			  } Elementary_functions;
			  
typedef	enum  {										/* NaN codes			*/
				NANSQRT		= (int) 0x0001,			/* invalid sqrt			*/
				NANADD		= (int) 0x0002,			/* invalid add			*/
				NANDIV		= (int) 0x0004,			/* invalid division		*/
				NANMUL		= (int) 0x0008,			/* invalid multiply		*/
				NANREM		= (int) 0x0009,			/* invalid rem or mod	*/
				NANASCBIN	= (int) 0x0011,			/* invalid ASCII string	*/
				NANCOMP		= (int) 0x0014,			/* error in comp - flt	*/
				NANZERO		= (int) 0x0015,			/* zero NaN				*/
				NANTRIG		= (int) 0x0021,			/* invalid trig arg		*/
				NANINVTRIG	= (int) 0x0022,			/* invalid inv trig arg	*/
				NANLOG		= (int) 0x0024,			/* invalid log arg		*/
				NANPOWER	= (int) 0x0025,			/* invalid power arg	*/
				NANFINAN	= (int) 0x0026,			/* invalid finance arg	*/
				NANINIT		= (int) 0x00FF			/* uninitialized var	*/
			  } NaN_codes;
			  

#define SetEnvironment(where) ( fp68k(where,FOSETENV) )
#define GetEnvironment(where) ( fp68k(where,FOGETENV) )

pascal void fp68k()			= 0xA9EB;				/* 68K arithemtic		*/
pascal void elems68k()		= 0xA9EC;				/* elementary functions	*/
pascal void Dec2Str();
pascal void Str2Dec();
pascal void CStr2Dec();


#endif
