/************************************************************************/
/*																		*/
/*	Copyright (C) 1986 THINK Technologies, Inc.  All rights reserved.   */
/*																		*/
/************************************************************************/

/*
	Storage function library.  All of the basic storage allocation and
	disposition routines provided with the LightspeedC compiler are contained
	in this module.  The header "storage.h" contains definitions for the routines
	contained herein.  Each of the routines are described below.  


Standard C Library storage procedures

calloc(count,size)		- allocate a cleared block of size*count bytes
clalloc(count,size)		- allocate a cleared block of size*count bytes
cfree(ptr)				- release block from calloc, clalloc, malloc, mlalloc
free(ptr)				- release block from calloc, clalloc, malloc, mlalloc
malloc(size)			- allocate a block of size bytes
mlalloc(size)			- allocate a block of size bytes
realloc(ptr,newsize)	- resize a block to newsize bytes
relalloc(ptr,newsize)	- resize a block to newsize bytes
*/

#include "Storage.h"

#ifndef _MemoryMgr_
#include "MemoryMgr.h"
#endif

#undef	NULL
#define NULL 	0L
#define CLEAR	1

#line 0 clalloc
char *clalloc(count,size)
unsigned long count;
unsigned long size;
{
	size *= count;
	
	asm
	{
		move.l	size,d0
		NewPtr	CLEAR
		move.w	d0,MemErr
		move.l	a0,d0
	}
}

#line 0 calloc
char *calloc(count, size)
unsigned int count;
unsigned int size;
{

	return (clalloc((long)count, (long)size));
}


#line 0 free
int free(ptr)
char *ptr;
{
	/* Get the handle back from the pointer */
	
	DisposPtr(ptr);
	
	return (MemErr ? -1 : 0);
}

#line 0 cfree
int cfree(ptr)
char *ptr;
{
	free(ptr);
}

#line 0 mlalloc
char *mlalloc(size)
unsigned long size;
{
	return NewPtr(size);
}

#line 0 malloc
char *malloc(size)
unsigned int size;
{
	return NewPtr(size);
}

#line 0 relalloc
char *relalloc(ptr,newsize)
char *ptr;
unsigned long newsize;
{
	unsigned long oldsize;
	char *pnew;
	
	SetPtrSize(ptr, newsize);
	
	if (MemError()) {
		pnew = NewPtr(newsize);
		if (MemError()) return (NULL);
		oldsize = GetPtrSize(ptr);
		if (oldsize < newsize)
			BlockMove(ptr, pnew, oldsize);
		else
			BlockMove(ptr, pnew, newsize);
		DisposPtr(ptr);
		return(pnew);
	} else return (ptr);
}
		

#line 0 realloc
char *realloc(ptr,newsize)
char *ptr;
unsigned newsize;
{
	return (relalloc(ptr, (long)newsize));
}

	