/*
	Routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.

*/
/*
 *  onexit
 *
 *  By calling "onexit", the programmer can arrange for up to NPROCS
 *  routines to be called just before program exit.  The routines are
 *  called with no arguments and in the reverse order in which they
 *  were supplied to "onexit".
 *
 *  "Onexit" returns its argument, the address of the routine to be
 *  called, or zero if it has already been called NPROCS times.
 *
 *  "Onexit" is built on a lower-level mechanism, "_onexit", which
 *  provides for a single routine to be called at termination.
 *
 */


typedef void (*Proc)();				/*  address of a proc  */

#define NPROCS	32					/*  max # of procs in list  */
static int nprocs = 0;				/*  actual # of procs in list  */
static Proc proctable[NPROCS];		/*  list of procs  */

static long _onexit = 0x4EED006A;	/*  "jmp $6A(a5)"  */

onexit_handler()
{
	while (nprocs>0)
		if (proctable[--nprocs])
			(*proctable[nprocs])();
}

#line 0 onexit()
Proc
onexit(proc)
Proc proc;
{
	if (nprocs == 0)
		(* ((Proc) &_onexit))(onexit_handler);
	
	return(nprocs < NPROCS ? proctable[nprocs++] = proc : 0);
}


