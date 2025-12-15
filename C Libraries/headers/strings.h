/**************************************************************************

	Header file for routines contained in "strings.c"
	 and "Unix_Strings.c".  Refer to those files
	for information on string function and implementation.

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.

**************************************************************************/


#ifndef _stringh_
#define _stringh_

/* Routines in string.lib */
 char	*stpblk();
 char	*stpbrk();
 char	*stpchr();
 char	*stpcpy();
 char	*strcat();
 char	*strchr();
 char	*strcpy();
 char	*strncat();
 char	*strncpy();
 char	*strpbrk();
 char	*strrchr();
 char	*strrpbrk();

/*  Default for these functions are int so they don't need to be declared
 int	stccpy();
 int	stcis();
 int	stclen();
 int	strcmp();
 int	strcspn();
 int	strlen();
 int	strncmp();
 int	strpos();
 int	strrpos();
 int	strspn();
 int	stscmp();
*/


/* parsing functions - in unix string.lib */
 char	*stpsym();
 char	*stptok();

/*
 int	stcarg();
 int	stcpm();
 int	stcpma();
*/

#endif