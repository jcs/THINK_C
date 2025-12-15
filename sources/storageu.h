/*************************************************************************

	Storage function library

UNIX compatibility storage procedures for level 1 and level 2 memory mgmt.

	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. 	

************************************************************************/

#ifndef _storageuh_
#define _storageuh_

/*  int allmem(); */
/*  int bldmem(); */
 char *getmem();
 char *getml();
 char *lsbrk();
 void rbrk();
/*  int rlsmem(); Default for these functions are int so they don't need to be declared*/
/*  int rlsml(); */
 void rstmem();
 char *sbrk();
 long sizmem();

#endif