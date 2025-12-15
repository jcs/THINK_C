/*************************************************************************

	Storage function library

Standard C storage procedures

	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. 	

************************************************************************/

#ifndef _storagech_
#define _storagech_

 void *calloc();
 void *clalloc();
/*  int cfree(); Default for these functions are int so they don't need to be declared*/
/*  int free(); */
 void *malloc();
 void *mlalloc();
 void *realloc();
 void *relalloc();

#endif