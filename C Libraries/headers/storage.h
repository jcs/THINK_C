/*************************************************************************

	Storage function library

Standard C storage procedures

	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. 	

************************************************************************/

#ifndef _storagech_
#define _storagech_

 char *calloc();
 char *clalloc();
/*  int cfree(); Default for these functions are int so they don't need to be declared*/
/*  int free(); */
 char *malloc();
 char *mlalloc();
 char *realloc();
 char *relalloc();

#endif