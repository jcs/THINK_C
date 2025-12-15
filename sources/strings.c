/*

	(C) Copyright THINK Technologies, Inc.  1986. All rights reserved.


	String function library.  All of the string routines provided with the
	LightSpeed C compiler are contained in this module.  The header
	"strings.h" contains all of the definitions for the routines contained
	herein.  Each of the routines are described below.  This table, and
	the functions in the file are arranged in alphabetical order.
	
	stccpy( s1, s2, n )		-	copy n character from s2 into s1
	stcis( s, set )			-	find first position in s not in set
	stcisn( s1, set )		-	find first position in s and in set
	stclen( s )				-	length of s
	stpblk( p )				-	return pointer to first non-blank in p
	stpbrk( s, set )		-	return pointer to first of set in s
	stpchr( s, c )			-	return pointer to c in s
	stpcpy( s1, s2 )		-	copy s2 into s1
	strcat( s1, s2 )		-	append s2 to s1
	strchr( s, c )			-	return pointer to c in s
	strcmp( s1, s2 )		-	return <0 if s1 < s2, =0 if s1 == s2, >0 if s1 > s2
	strcpy( s1, s2 )		-	copy s2 into s1
	strcspn( s, set )		-	find first position in s and in set
	strlen( s )				-	length of s
	strncat( s1, s2, n )	-	append up to n chars from t into s
	strncmp( s1, s2, n )	-	for n chars of s1,
								return <0 if s1 < s2, =0 if s1 == s2, >0 if s1 > s2
	strncpy( s1, s2, n )	-	copy up to n chars from s2 to s1
	strpbrk( s, set )		-	return pointer to first of set in s
	strpos( s, c )			-	find first position of c in s
	strrchr( s, c )			-	return pointer to last occurance of c in s
	strrpbrk( s, set )		-	return pointer last char in s and in set
	strrpos( s, c )			-	find position of last occurance of c in s
	strspn( s, set )		-	find first occurance in s not in set
	stscmp( s1, s2 )		-	return <0 if s1 < s2, =0 if s1 == s2, >0 if s1 > s2

	In order to minimize the size of the library, some functions are used
	as aliases for others.  The list below defines the mapping used.
	Routines not in this list are explicitly coded.
	
			stcis		->	strspn
			stcisn		->	strcspn
			stclen		->	strlen
			stpbrk		->	strpbrk
			stpchr		->	strchr
			stpcpy		->	strcpy
			strcmp		->	strncmp
			stscmp		->	strncmp
*/

#include	"stdio.h"
#include	"ctype.h"
#include	"strings.h"

#line 0 stccpy

stccpy(s1, s2, n)
register char *s1, *s2;
register int n;
{
register char *s0 = s1;
	
	if (n <= 0) return (0);
	
	while (n-- && (*s1++ = *s2++));

	if (n && *(s1-1)) *s1 = '\0';

	return (s1-s0-1);
}


#line 0 stcis

stcis(s, set)
char *s, *set;
{
	return (strspn(s, set));
}


#line 0 stcisn

stcisn(s1, set)
char *s1, *set;

{
	return (strcspn(s1, set));
}


#line 0 stclen

stclen(s)
char *s;
{
	return (strlen(s));
}


#line 0 stpblk

char *stpblk(p)
register char *p;
{
	while (!(isspace(*p))) p++;

	return (p);
}

#line 0 stpbrk

char *stpbrk(s, set)
char *s, *set;

{
	return (strpbrk(s, set));
}

#line 0 stpchr

char *stpchr( s, c )
char *s, c;
{
	return (strchr(s, c));
}

#line 0 stpcpy

char *stpcpy(s1, s2)
char *s1, *s2;
{
	return (strcpy(s1, s2));
}

#line 0 strcat

char *strcat( s1, s2 )
char *s1, *s2;
{
	strcpy(s1+strlen(s1), s2);
	
	return (s1);
}


#line 0 strchr

char *strchr(s, c)
register char *s,c;
{
	
	while ((*s != c) && *s) s++;
	
	return ( *s == c ? s : NULL );
}


#line 0 strcmp

strcmp(s1, s2)
char *s1, *s2;
{
	for (; *s1 == *s2 ; s1++, s2++) if (!*s1) break;

	return (*s1 - *s2);

}


#line 0 strcpy

char *strcpy(s1,s2)
register char *s1, *s2;
{
char *s = s1;

	while (*s1++=*s2++);
	
	return (s);
}


#line 0 strcspn

strcspn(s, set)
register char *s;
char *set;

{
register char *t;
register int count = 0;
	
	while (*s)
	{
		t = set;
		while (*t && (*s != *t)) t++;
		if (!*t)
		{
			s++;
			count++;
		}
		else
			break;
	}
	
	return (count);
}


#line 0 strlen

strlen(s)
register char *s;
{
char *s0 = s;

	while (*s++);
	return (s-s0-1);
}


#line 0 strncat

char *strncat(s1, s2, n)
register char *s1, *s2;
register int n;
{
char *s0 = s1;
	
	if (n <= 0) return ( s1 );
		
	while (*s1) s1++;
	
	while ((*s1++ = *s2++) && (--n));

	if (*(s1 - 1)) *s1 = '\0';

	return (s0);
}


#line 0 strncmp

strncmp(s1, s2, n)
register char *s1, *s2;
register int n;
{
	if (n <= 0) return ( 0 );
	for (; --n && (*s1 == *s2); s1++, s2++)
		if (!*s1) break;
		
	return (*s1 - *s2);
}


#line 0 strncpy

char *strncpy(s1, s2, n)
register char *s1, *s2;
register int n;
{
char *s0 = s1;
	
	if (n > 0)
	{
		while (n-- && (*s1++ = *s2++));
	
		while (n>0)
		{	/* pad out to n chars -- H&S specs it this way... */
		
			*s1++ = '\0';
			n--;
		}
	}
		
	return (s0);
}


#line 0 strpbrk

char *strpbrk(s, set)
register char *s;
char *set;

{
register char *t;
	
	for (; *s ; s++)
	{
		for (t = set; *t && (*s != *t); t++);

		if (*t) return (s);
	}
	
	return (NULL);
}


#line 0 strpos

strpos(s, c)
register char *s, c;
{	
char *s0 = s;

	while ((*s != c) && *s) s++;
	
	return ( *s == c ? s-s0 : -1 );
}


#line 0 strrchr

char *strrchr( s, c )
register char *s, c;
{
register char *p;
		
	for (p=s+strlen(s); p>=s; p--) if (*p==c) return (p);

	return (NULL);
}


#line 0 strrpbrk

char *strrpbrk(s, set)
char *s;
char *set;
{
register char *t, *p;
register long xs = (long) s;

	for (p=s+strlen(s); p>= (char*)xs ; p--)
	{
		for (t=set; *t; t++)
			if (*p == *t) return (p);
	}
	
	return (NULL);
}


#line 0 strrpos

strrpos(s, c)
register char *s, c;
{	
register char *p;
register long xs = (long) s;

	for (p=s+strlen(s); p>=(char*)xs; p--)
		if (*p == c) return (p-s);

	return (-1);
}

#line 0 strspn

strspn(s, set)
register char *s;
char *set;
{
char *s0 = s;
register char	*t;
	
	for (; *s ; s++)
	{
		for (t = set; *t ; t++) if (*s == *t) break;
			
		if (!*t) break;
	}
	
	return (s-s0);
}


#line 0 stscmp

stscmp(s1,s2)
char *s1, *s2;
{
	return (strcmp(s1, s2));
}
