
/*
 *  setjmp.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

int setjmp(void);
void longjmp(void);


int
setjmp()
{
	asm {
		moveq	#0,d0
		movea.l	(sp)+,a1
		movea.l	(sp),a0
		movem.l	d3-d7/a1-a4/a6-a7,(a0)
		jmp		(a1)
	}
}


void
longjmp()
{
	asm {
		addq.l	#4,sp
		movea.l	(sp)+,a0
		move.w	(sp),d0
		bne.s	@1
		moveq	#1,d0
@1		movem.l	(a0),d3-d7/a1-a4/a6-a7
		jmp		(a1)
	}
}
