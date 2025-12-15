
/*
 *  setjmp.c
 *
 *  Copyright (c) 1991 Symantec Corporation.  All rights reserved.
 *
 */

#pragma options(!require_protos)


void
longjmp(/* jmp_buf, int */)
{
	asm {
		addq.l	#4,sp
		movea.l	(sp)+,a0
#if __option(int_4)
		move.l	(sp),d0
#else
		move.w	(sp),d0
#endif
		bne.s	@1
		moveq	#1,d0
@1		movem.l	(a0)+,d3-d7/a1-a4/a6-a7
		jmp		(a1)
	}
}
