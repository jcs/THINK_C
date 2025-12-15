/*
;	(C) Copyright THINK Technologies, Inc.  1986. All rights reserved.
;
;
;	Assembly language string procedures.  This module comprises the string 
;	library. Certain functions are more efficient done this way than in
;	straight C since LightspeedC is not optimized for the kind of
;	specialized string handling done here.
;
*/

/*************************************************************************/

stccpy()
{
	asm
	{
		movem.l	4(a7),a0-a1	
		move.l	a0,d1
		move.w	12(a7),d0
		subq	#1,d0
		bge.s	@stccpy1
stccpyx:
		move.l	a0,d0
		sub.l	d1,d0
		return
stccpy1:
		move.b	(a1)+,(a0)+
		dbeq	d0,@stccpy1	; if flags were 0 or count == -1, exit loop
		tst.b	-(a0)
		beq.s	@stccpyx
		tst.w	d0			; did count go to zero?
		blt.s	@stccpyx	; yes, don't add zero on end
		addq.l	#1,a0		; point to new end of string
		clr.b	(a0)		; zero it out
		bra.s	@stccpyx
		return
	}
}

/*************************************************************************/

stpblk()	/* space codes are hard-wired, taken from stddata_ctype.c */
{
	asm
	{
		move.l	4(a7),a0
stpblk1:
		cmp.b	#32,(a0)	; is it a space?
		beq.s	@stpblkx
		cmp.b	#3,(a0)		; is it ^C (ETX)?
		beq.s	@stpblkx
		cmp.b	#9,(a0)		; is it less than 9?
		blt.s	@stpblk2	; yes, no white space chars there
		cmp.b	#13,(a0)	; is it less than or equal to 13?
		ble.s	@stpblkx	; if so, 9-13 are all white space chars
stpblk2:
		addq.l	#1,a0		; look at next character in memory
		bra.s	@stpblk1
stpblkx:
		move.l	a0,d0
		return
	}
}

/*************************************************************************/

strcat()
{
	asm
	{
		movem.l	4(a7),a0-a1
		move.l	a0,d0
strcat1:
		tst.b	(a0)+		; find end of string1 (zero byte)
		bne.s	@strcat1	; using tight loop
		subq.l	#1,a0		; back up one
strcat2:
		move.b	(a1)+,(a0)+	; now copy string2 onto end of string1
		bne.s	@strcat2	; again using tight loop
		return
	}
}

/*************************************************************************/

strchr()
{
	asm
	{
		move.l	4(a7),a0
		move.b	9(a7),d2
		moveq	#0,d0
strchr1:
		move.b	(a0)+,d1
		bne.s	@strchr2
		tst.b	d2		; special case if searching for 0
		beq.s	@strchr3
		return
strchr2:
		cmp.b	d2,d1
		bne.s	@strchr1
strchr3:
		move.l	a0,d0
		subq.l	#1,d0
		return
	}
}

stpchr()	/* synonym for strchr */
{
	asm
	{
		jmp	strchr
	}
}

/*************************************************************************/

strcmp()
{
	asm
	{
		movem.l	4(a7),a0-a1
strcmp1:
		cmpm.b	(a1)+,(a0)+
		bne.s	@strcmpx
strcmp2:
		tst.b	-1(a0)		; did string1 end?
		bne.s	@strcmp1
strcmpx:
		move.b	-(a0),d0	; return (*s1 - *s2)
		sub.b	-(a1),d0
		ext.w	d0
		return
	}
}

stscmp() 	/* synonym for strcmp */
{
	asm
	{
		jmp	strcmp
	}
}


/*************************************************************************/

strcpy()
{
	asm
	{
		movem.l	4(a7),a0-a1
		move.l	a0,d0		; return ptr to start of destination string
strcpy1:
		move.b	(a1)+,(a0)+	; copy until we pass a
		bne.s	@strcpy1	; zero byte
		return
	}
}

stpcpy()	/* synonym for strcpy */
{
	asm
	{
		jmp	strcpy
	}
}

/*************************************************************************/

strcspn()			/* a0 = s, d1 = set, a1 = t */
{
	asm
	{
		move.l	4(a7),a0
		move.l	8(a7),d1
strcspn1:
		tst.b	(a0)		; is *s zero?
		beq.s	@strcspnx	; yes, exit
		move.l	d1,a1		; t = set
strcspn2:
		tst.b	(a1)		; is *t zero?
		beq.s	@strcspn3	; yes, try next *s
		cmpm.b	(a0)+,(a1)+	; is char in set?
		subq.l	#1,a0		; no such inst as cmpm (a0),(a1)+
		beq.s	@strcspnx	; yes, exit
		bra.s	@strcspn2
strcspn3:
		addq.l	#1,a0		; yes, loop through for next char in s
		bra.s	@strcspn1
strcspnx:
		move.l	a0,d0		; subtract current pos from orig
		sub.l	4(a7),d0	; to get count
		return
	}
}

stcisn() 		/* synonym for strcspn */
{
	asm
	{
		jmp	strcspn
	}
}

/*************************************************************************/

strlen()
{
	asm
	{
		move.l	4(a7),a0
strlen1:
		tst.b	(a0)+
		bne.s	@strlen1
		move.l	a0,d0
		sub.l	4(a7),d0
		subq.l	#1,d0
		return
	}
}

stclen() 	/* synonym for strlen */
{
	asm
	{
		jmp	strlen
	}
}

/*************************************************************************/

strncat()
{
	asm
	{
		movem.l	4(a7),a0-a1
		move.l	a0,d0
		move.w	12(a7),d1
		ble.s	@strncat3
strncat1:
		tst.b	(a0)+
		bne.s	@strncat1	; find end of string1
		subq.l	#1,a0
		subq.w	#1,d1		; offset by 1 for dbeq
strncat2:
		move.b	(a1)+,(a0)+	; copy string2 onto end of string1
		dbeq	d1,@strncat2
		tst.b	-1(a0)		; did we copy a zero?
		beq.s	@strncat3	; yes
		clr.b	(a0)		; no, add a zero on end
strncat3:
		return
	}
}

/*************************************************************************/

strncmp()
{
	asm
	{
		movem.l	4(a7),a0-a1
		clr.w	d0
		move.w	12(a7),d1
		ble.s	@strncmp2
strncmp1:
		cmpm.b	(a0)+,(a1)+
		beq.s	@strncmp3
strncmpx:
		move.b	-(a0),d0
		sub.b	-(a1),d0
		ext.w	d0
strncmp2:
		return
strncmp3:
		subq.w	#1,d1
		beq.s	@strncmpx
		tst.b	-1(a0)
		beq.s	@strncmpx
		bra.s	@strncmp1
		return
	}
}

/*************************************************************************/

strncpy()
{
	asm
	{
		movem.l	4(a7),a0-a1
		move.l	a0,d0
		move.w	12(a7),d1
		bgt.s	@strncpy1
strncpyx:
		return
strncpy1:
		move.b	(a1)+,(a0)+
		beq.s	@strncpy2	; if zero byte, see if we need to fill
		subq.w	#1,d1
		bgt.s	@strncpy1	; is count exhausted?
		beq.s	@strncpyx	; yes, quit now
strncpy2:
		subq.w	#1,d1
		beq.s	@strncpyx
		clr.b	(a0)+		; zero end of string until count runs out
		bra.s	@strncpy2
	}
}

/*************************************************************************/

strpbrk()
{
	asm
	{
		move.l	4(a7),a0	; a0 = s
		move.l	8(a7),d1	; d1 = set
		moveq	#0,d0
strpbrk1:
		tst.b	(a0)		; *s zero?
		beq.s	@strpbrkx
		move.l	d1,a1		; t = set
strpbrk2:
		move.b	(a1)+,d2
		bne.s	@strpbrk3
		addq.l	#1,a0		; reached end of set
		bra.s	@strpbrk1	; try next char in s
strpbrk3:
		cmp.b	(a0),d2		; *s == *t ?
		bne.s	@strpbrk2	; if not, try next *t
		move.l	a0,d0		; yes, return s
strpbrkx:
		return
	}
}

stpbrk() 	/* synonym for strpbrk */
{
	asm
	{
		jmp	strpbrk
	}
}

/*************************************************************************/

strpos()
{
	asm
	{
		move.l	4(a7),a0
		move.b	9(a7),d0
strpos1:
		move.b	(a0)+,d1
		bne.s	@strpos2
		tst.b	d0			; special case searching for 0
		beq.s	@strpos3
		moveq	#-1,d0		; return -1 if not found
		return
strpos2:
		cmp.b	d0,d1
		bne.s	@strpos1	; no match, try again
strpos3:
		move.l	a0,d0		; matched, return index into string
		sub.l	4(a7),d0
		subq.w	#1,d0
		return
	}
}

/*************************************************************************/

strrchr()				/* return ptr to last occurrence of char */
{
	asm
	{
		move.l	4(a7),a0	; in the string
		move.b	9(a7),d1
		moveq	#1,d0
strrchr1:
		move.b	(a0)+,d2
		beq.s	@strrchr3
		cmp.b	d1,d2
		bne.s	@strrchr1
		move.l	a0,d0		; remember last occurrence + 1
		bra.s	@strrchr1
strrchr3:
		tst.b	d1		; special case searching for 0
		bne.s	@strrchr4
		move.l	a0,d0
strrchr4:
		subq.l	#1,d0
		return
	}
}

/*************************************************************************/

strrpbrk()
{
	asm
	{
		move.l	4(a7),a0
		move.l	8(a7),d1
		moveq	#0,d0
strrpbrk1:
		tst.b	(a0)
		beq.s	@strrpbrkx
		move.l	d1,a1
strrpbrk2:
		move.b	(a1)+,d2
		beq.s	@strrpbrk3
		cmp.b	(a0),d2
		bne.s	@strrpbrk2
		move.l	a0,d0
strrpbrk3:
		addq.l	#1,a0
		bra.s	@strrpbrk1
strrpbrkx:
		return
	}
}

/*************************************************************************/

strrpos()
{
	asm
	{
		move.l	4(a7),a0
		move.l	a0,a1
		move.b	9(a7),d1
		move.l	a0,d0	
strrpos1:
		move.b	(a0)+,d2
		beq.s	@strrpos3
		cmp.b	d1,d2
		bne.s	@strrpos1
		move.l	a0,d0
		bra.s	@strrpos1
strrpos3:
		tst.b	d1
		bne.s	@strrpos4
		move.l	a0,d0
strrpos4:
		sub.l	a1,d0
		subq.w	#1,d0
		return
	}
}

/*************************************************************************/

strspn()				/* a0 = s, d1 = set, a1 = t */
{
	asm
	{
		move.l	4(a7),a0
		move.l	8(a7),d1
strspn1:
		tst.b	(a0)		; is *s zero?
		beq.s	@strspnx	; yes, exit
		move.l	d1,a1		; t = set
strspn2:
		tst.b	(a1)		; is *t zero?
		beq.s	@strspnx	; yes, exit since char must not be in set
		cmpm.b	(a0)+,(a1)+	; is char in set?
		subq.l	#1,a0		; no such inst as cmpm (a0),(a1)+
		bne.s	@strspn2	; loop through contents of set
strspn3:
		addq.l	#1,a0		; yes, loop through for next char in s
		bra.s	@strspn1
strspnx:
		move.l	a0,d0		; subtract current pos from orig
		sub.l	4(a7),d0	; to get count
		return
	}
}

stcis() 	/* synonym for strspn */
{
	asm
	{
		jmp	strspn
	}
}


