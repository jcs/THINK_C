/*
	Unix/Lattice string parsing functions for Lightspeed.
	
	This library implements the string based parsing routines.
	
	Routines defined in this module:
		stcarg		- get an argument
		stpcm		- unanchored pattern match
		stpcma		- anchored pattern match
		stpsym		- get a symbol from a string
		stptok		- get a token from a string	
	
	
	(C) Copyright 1986 THINK Technologies, Inc.  All rights reserved.
*/

#include	"strings.h"


/*
	Scan string S until a character in B is found.  If none is found, then a
	zero is returned, otherwise the number of characters before the break
	character is returned.  Quoted strings and literals are skipped. Also,
	the backslash is recognized as an escape character.
	
	Clarification: if no match in B is found, the value returned is the
	length of the string.  If the first character matches, then the value
	returned would be zero.  The value returned can be used as an index
	into the string (starting from 0) which points to the break character,
	or is equal to the length of the string if there is no break character.
*/
#line 0 stcarg 
int stcarg( s, b )
char			*b;							/* break char set			*/
register char	*s;							/* source string			*/
{
register char	c;							/* string terminator		*/
register char	*t;							/* break set temporary		*/
register char	*s0 = s;					/* original value of s		*/

	while ( *s )
		if ( *s == '"' || *s == '\'')
		{
			for (c = *s++; (*s) && (*s != c); s++)
			;
			s++;
		}
		else
			if ( *s == '\\' ) s++;
			else
			{
				for (t = b; (*t) && (*s != *t); t++ )
				;
				
				if ( *t ) break;
				
				s++;
			}

	return( s-s0 );
}


/*	Scan string S for first substring that matches the pattern in P.  If a
	pattern is found, then *Q is set to point to the start of the substring,
	and it's length is returned.  If the string is not found, then the length
	returned is zero, and Q is unchanged.
	
*/
#line 0 stcmp
int stcpm( s, p, q )
char				*p;							/* pattern string			*/
char				**q;						/* points to matched string	*/
register char		*s;							/* source string			*/
{
	register int	i;
	
	while ( *s )
		if ( (i = stcpma( s, p )) )
			{
			*q = s;
			return( i );
			}
		else
			s++;
	return( 0 );
}


/*	Determine if string S starts with the pattern indicated in P.  If it does,
	it indicates the number of characters matched from the pattern.  If not,
	it returns zero.
*/
#line 0 stcpma 
int stcpma( string, pattern )
register char		*pattern;					/* pattern to match			*/
register char		*string;					/* character to match		*/
{	
	register char	c;							/* current pattern char		*/
	char			*start	= string;			/* start of input string	*/

	
	while ( *pattern )
		if ( *pattern == '?' )
			{
			string++;
			pattern++;
			}
		else
			{
			c = *pattern++;
			if ( c == '\\' )
			{
				switch (*pattern)
				{
				case '*':
				case '+':
				case '?':
							c = *pattern++;
							break;
				default:
							continue;
				}
			}
			
			if ( *pattern == '*' )
				{ /* matches 0 .. n of C */
				pattern++;
				while ( *string == c )
					string++;
				}
			else if ( *pattern == '+' )
				{ /* matches 1 .. n of C */
				pattern++;
				if ( *string == c )
					while ( *string == c )
						string++;
				else
					break;
				}
			else if ( c == *string )
				string++;
			else
				break;
			}
	return( string - start );
}


/*
	Return pointer to next symbol in input string.  A valid symbol starts
	with a letter and is alphanumeric after that.  Leading white space is not
	skipped.  If no symbol is found, S is returned, and SYM has a NULL as the
	first byte.  SYM is always NULL terminated.
*/
#line 0 stpsym
char *stpsym( s, sym, symlen )
register char		*s;							/* pointer to input string	*/
register char		*sym;						/* pointer to output string	*/
register int		symlen;						/* sizeof( sym )			*/
{
	if ( (*s >= 'a' && *s <= 'z') || (*s >= 'A' && *s <= 'Z') )
		while ( (*s >= 'a' && *s <= 'z') || (*s >= 'A' && *s <= 'Z') ||
				(*s >= '0' && *s <= '9' ) )
			{
			if (symlen > 1)
				{
				symlen--;
				*sym++ = *s;
				}
			s++;
			}
	*sym = '\0';
	return( s );
}

/* duplicated here from strings.c for self-containment of unix strings */

static int strcspn()			/* a0 = s, a1 = set, a2 = t */
{
	asm
	{
		movem.l	4(a7),a0-a1
strcspn1:
		tst.b	(a0)		; is *s zero?
		beq.s	@strcspnx	; yes, exit
		move.l	a1,a2		; t = set
strcspn2:
		tst.b	(a2)		; is *t zero?
		beq.s	@strcspn3	; yes, try next *s
		cmpm.b	(a0)+,(a2)+	; is char in set?
		subq.l	#1,a0		; no such inst as cmpm (a0),(a2)+
		beq.s	@strcspnx	; yes, exit
		bra.s	@strcspn2
strcspn3:
		addq.l	#1,a0		; yes, loop through for next char in s
		bra.s	@strcspn1
strcspnx:
		move.l	a0,d0		; subtract current pos from orig
		sub.l	4(a7),d0	; to get count
		return
	}
}

static char *strncpy()
{
	asm
	{
		movem.l	4(a7),a0-a1
		move.l	a0,d0
		move.w	12(a7),d1
		bgt.s	@strncpy1
strncpyx:
		return
strncpy1:
		move.b	(a1)+,(a0)+
		beq.s	@strncpy2	; if zero byte, see if we need to fill
		subq.w	#1,d1
		bgt.s	@strncpy1	; is count exhausted?
		beq.s	@strncpyx	; yes, quit now
strncpy2:
		subq.w	#1,d1
		beq.s	@strncpyx
		clr.b	(a0)+		; zero end of string until count runs out
		bra.s	@strncpy2
	}
}


/*
	Return the next token from S in TOK.  The break characters for the ending
	of token are in BRK.  Leading whitespace is not skipped.  If no token is
	found, then S is returned.  TOK is always NULL terminated.
*/
#line 0 stptok 
char *stptok( s, tok, toklen, brk )
char				*brk;						/* pointer to break string	*/
char				*s;							/* pointer to input string	*/
char				*tok;						/* pointer to output string	*/
int					toklen;						/* sizeof( tok )			*/
{
	register int	i;
	
	i = strcspn( s, brk );
	strncpy( tok, s, i = i < toklen ? i : toklen - 1 );
	tok[i] = '\0';
	return( s + i );
}