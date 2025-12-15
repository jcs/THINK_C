/*
	Routines for LightspeedCª

	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved.

*/

/* This module is purely for identification of the standard i/o release,
	however, for those diehards who wanted it, it does contain a
	perfectly usable function that returns a pointer to a string that
	contains the version of standard i/o */
	
#define	STDIO_VERSION	"LightspeedCª Libraries 1.57"

/* return the library version number of stdio */


#line 0 std_ver()
char *std_ver()
{
	return (STDIO_VERSION);
	
	"(C) Copyright 1986 THINK Technologies,Inc. All rights reserved";
}
