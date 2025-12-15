/*
 * signal.h
 *
 * defines the values for signal() in the unix emulation library
 *
 * (C) Copyright 1985, 1986. THINK Technologies Inc. All rights reserved.
 */

#ifndef _signalh_
#define _signalh_

#define SIGHUP	1
#define SIGINT	2	/* signal on ^c or ^. from keyboard when using stdio */
#define SIGQUIT	3
#define	SIGILL	4
#define	SIGTRAP	5
#define	SIGIOT	6
#define	SIGEMT	7
#define	SIGFPE	8
#define	SIGKILL	9	/* send signal to a task (only one in this case)	*/
#define	SIGBUS	10
#define	SIGSEGV	11
#define	SIGSYS	12
#define	SIGPIPE	13
#define	SIGALRM	14
#define	SIGTERM	15	/* signal on exit, equivalent to onexit() function */
#define	SIGUSR1	16
#define	SIGUSR2	17
#define	SIGCLD	18
#define	SIGPWR	19

#define	_SIGMAX	19	/* 19 possible signals in this implementation */

#define SIG_DFL	1L
#define SIG_IGN	2L

int (*signal())();

#endif
