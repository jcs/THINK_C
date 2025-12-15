
/*
 *  atexit.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdlib.h"
#include "stdio.h"
#include "ansi_private.h"
#include <asm.h>
#include <OSUtil.h>


#define MAXEXIT			32

/*
 *  There are slots for MAXEXIT+2 shutdown routines:
 *
 *		0				reserved for stdio shutdown
 *		1				reserved for console shutdown
 *		2 .. MAXEXIT+1	available for user shutdown routines
 *
 *  The routines will be called in descending slot order.  Therefore,
 *  the console shutdown routine (if any) and the stdio shutdown routine
 *  (if any) are always called last.
 *
 *  Shutdown routines installed with "atexit" (including the stdio and
 *  console shutdown routines) are called only on normal termination, i.e.
 *  calling "exit" or returning from "main".
 *
 *  Shutdown routines installed with "_atexit" are called on "ExitToShell"
 *  as well as on normal termination.
 *
 *  When initiating any other form of termination (e.g. "Launch"), the
 *  user can call "_exiting" to force shutdown routines to be called.
 *
 */

int _abnormal_exit;

typedef void (*Proc)();

static struct proc {
	Proc			proc;		/*  non-zero -> shutdown routine  */
	short			always;		/*  false -> call only on normal exit  */
} exitproc[MAXEXIT + 2];

static int next = 2;
static Proc oldexit, oldES;
static char *ptrES;

static void normal_exit(void);
static void newES(void);
static void nop(void);


/*
 *  atexit - install user shutdown routine
 *
 */

int
atexit(proc)
Proc proc;
{
	register struct proc *p;

	if (next > MAXEXIT + 1)
		return(-1);
		
			/*  install proc in table  */
			
	p = &exitproc[next++];
	p->proc = proc;
/*	p->always = 0;	*/
	if (!oldexit) {
		proc = normal_exit;
		
			/*  install atexit vector  */
			
		asm {
			move.l	0x6C(a5),oldexit
			move.l	proc,0x6C(a5)
		}
	}
	return(0);
}


/*
 *  _atexit - install a critical shutdown routine
 *
 *  Routines installed with "_atexit" are called even if the program does
 *  not terminate normally, provided only that "ExitToShell" is called.
 *
 */

int
_atexit(proc)
Proc proc;
{
	register struct proc *p;
	
	if (next > MAXEXIT + 1)
		return(-1);
		
			/*  install proc in table  */
			
	p = &exitproc[next++];
	p->proc = proc;
	p->always = 1;
	if (!oldES) {
		proc = newES;
		
			/*  save original ExitToShell  */
			
		asm {
			move.w	#0xA9F4,d0		;  _ExitToShell
			_GetTrapAddress
			move.l	a0,oldES
		}
		
			/*  (64K ROM only) allocate intercept in sysheap  */
		
		asm {
			movea.l	proc,a0
			tst.w	ROM85
			bpl.s	@1
			moveq	#6,d0
			_NewPtr  SYS
			move.l	a0,ptrES
			move.w	#0x4EF9,(a0)	;  JMP abs.L
			move.l	proc,2(a0)
@1		}

			/*  install ExitToShell intercept  */
		
		asm {
			move.w	#0xA9F4,d0		;  _ExitToShell
			_SetTrapAddress
		}
	}
	return(0);
}


/*
 *  __atexit_console - install console shutdown routine
 *
 *  This is called when a console window is opened.
 *
 */

void
__atexit_console(proc)
Proc proc;
{
	int save = next;
	
	next = 1;
	atexit(proc);
	next = save;
}


/*
 *  __atexit_stdio - install stdio shutdown routine
 *
 *  This is called when stdio opens a file.
 *
 */

void
__atexit_stdio(proc)
Proc proc;
{
	int save = next;
	
	next = 0;
	_atexit(proc);
	next = save;
}


/*
 *  exit - normal program termination
 *
 *  The exit status is ignored.
 *
 */

void
exit(i)
int i;
{
	asm {
		movea.l	0x6C(a5),a0
		jsr		(a0)			;  call atexit vector
		_ExitToShell
	}
}


/*
 *  _exit - abnormal program termination
 *
 *  The exit status is ignored.
 *
 */

void
_exit(i)
int i;
{
	ExitToShell();
}


/*
 *  normal_exit - atexit vector
 *
 */

static void
normal_exit()
{
	_exiting(1);
}


/*
 *  newES - ExitToShell intercept
 *
 */

static void
newES()
{
	_exiting(0);
	ExitToShell();
}


/*
 *  _exiting - perform shutdown activity
 *
 *  The argument controls which shutdown routines should be called:
 *
 *		_exiting(1)		call all installed shutdown routines
 *		_exiting(0)		call only routines installed with "_atexit"
 *
 */

void
_exiting(normally)
int normally;
{
	register struct proc *p = &exitproc[MAXEXIT + 2];
	Proc proc;
	int i;
	
		/*  call installed routines  */
	
	SetUpA5();
	if (!normally)
		_abnormal_exit = 1;
	p = &exitproc[MAXEXIT + 2];
	for (i = MAXEXIT + 2; i--; ) {
		if (proc = (--p)->proc) {
			p->proc = 0;
			if (normally || p->always)
				(*proc)();
		}
	}
	
		/*  deallocate ExitToShell intercept  */
		
	asm {
		move.l	ptrES,d0
		beq.s	@1
		movea.l	d0,a0
		_DisposPtr
		clr.l	ptrES
@1	}

		/*  remove ExitToShell intercept  */
		
	asm {
		move.l	oldES,d0
		beq.s	@2
		movea.l	d0,a0
		move.w	#0xA9F4,d0
		_SetTrapAddress
		clr.l	oldES
@2	}

		/*  call original exit proc  */

	asm {
		movea.l	0x6C(a5),a0
		move.l	oldexit,d0
		beq.s	@3
		movea.l	d0,a0
@3		jsr		(a0)
	}
	oldexit = nop;
	RestoreA5();
}


/*
 *  nop - do nothing
 *
 */

static void
nop()
{
}
