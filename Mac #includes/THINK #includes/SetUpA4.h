
/*
 *  SetUpA4.h
 *
 *  Copyright (c) 1991 Symantec Corporation.  All rights reserved.
 *
 *  This defines "SetUpA4()" and "RestoreA4()" routines that will work
 *  in all A4-based projects.
 *
 *  "RememberA4()" or "RememberA0()" must be called in advance to
 *  store away the value of A4 where it can be found by "SetUpA4()".
 *  The matching calls to "RememberA4()" (or "RememberA0()") and
 *  "SetUpA4()" *MUST* occur in the same file.
 *
 *  Note that "RememberA4()", "RememberA0()" "SetUpA4()", and
 *  "RestoreA4()" are not external.  Each file that uses them must
 *  include its own copy.
 *
 *  If this file is used in the main file of a code resource with
 *  "Custom Headers", be sure to #include it *AFTER* the custom
 *  header!  Otherwise, the code resource will begin with the code
 *  for the function "__GetA4()", defined below.
 *
 */

#if THINK_C

static void
__GetA4(void)
{
	asm {
		bsr.s	@1
		dc.l	0			;  store A4 here
@1		move.l	(sp)+,a1
	}
}


#define RememberA4()	do { __GetA4(); asm { move.l a4,(a1) } } while (0)
#define RememberA0()	do { __GetA4(); asm { move.l a0,(a1) } } while (0)

#define SetUpA4()		do { asm { move.l a4,-(sp) } __GetA4(); asm { move.l (a1),a4 } } while (0)
#define RestoreA4()		do { asm { move.l (sp)+,a4 } } while (0)

#else

static void __GetA4(void)
{
	asm(
		0x6104,			// bsr.s 6(pc)
		0x0000, 0x0000,	// dc.l	0
		0x225F			// movea.l (a7)+, a1
	);
}

inline void RememberA4(void)
{
	__GetA4();
	asm(0x228C);	// move.l a4,(a1)
}

inline void RememberA0(void)
{
	__GetA4();
	asm(0x2288);	// move.l a0,(a1)
}

inline void SetUpA4(void)
{
	asm(0x2F0C);	// move.l a4,-(a7)
	__GetA4();
	asm(0x2851);	// move.l (a1), a4
}

inline void RestoreA4(void)
{
	asm(0x285F);	// move.l (sp)+, a4
}

#endif
