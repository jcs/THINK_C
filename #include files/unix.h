/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. 	*/

#ifndef _unixh_
#define _unixh_

#ifndef _timeh_
#include "time.h"
#endif	_timeh_

#ifndef	_errnoh_
#include "errno.h"
#endif	_errnoh_

#ifndef	_ioh_
#include "io.h"
#endif	_ioh_

#ifndef	_signalh_
#include "signal.h"
#endif	_signalh_

/* _UnixFPU_ is used to tell stdio whether to work with 80-bit (SANE) doubles
	or with 96-bit (68881) doubles. By default, it's undefined; if you
	are using 68881 code generation and wish to use stdio, uncomment the
	declaration and rebuild stdio and sprintf (there are only two files
	to recompile.
	
	<stdio.h> has a similar #define in it, called _FPU_, and it will have 
	to be changed under the same conditions.
*/

#define _UnixFPU_

double atof();
long	atol();
long	lseek();
long	tell();

void	exit();
void	_exit();
void	abort();
void	setmem();
void	repmem();
void	movmem();
void	perror();
void	eraseplot();
void	line();
void	circle();
void	move();
void	cont();
void	point();
void	label();
void	sleep();
char	*cgetpid();
char	*locv();

/*	Default for these functions are int so they don't need to be declared
int		atoi();
int		getuid();
int		setuid();
int		getpid();
int		setpid();
int		stcu_d();
int		stci_d();
int		stch_i();
int		stcd_i();
int		getw();
int		putw();
int		ttyn();
int		stspfp();
int		setbuf();
int		setnbuf();
*/
#endif
