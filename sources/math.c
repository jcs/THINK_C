/*

	Standard Unix math library for LightspeedCª.

	(C) Copyright 1986 THINK Technologies, Inc.  All rights reserved.

	See Harbison & Steele's C:A Reference Manual chapter 11 for details

*/


#include	"stdio.h"
#include	"math.h"
#include	"sane.h"

#define		C					(0.00000000011641532183)

/* The following value is the largest possible positive number that can be
	represented by the double format */
	
static union {
unsigned int plusdoubleparts[5];
double plusdouble;
} max = {0x7FFE, 0x7FFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* The following value is positive infinity as represented by SANE */
	
static union {
unsigned int plusdoubleparts[5];
double plusdouble;
} inf = {0x7FFF, 0, 0, 0, 0};

/* The following value is the base 2 logarithm of 10.0 as represented
	by a double value returned by SANE */

static union {
unsigned int tenparts[5];
double ten;
} log2of = {0x4000, 0xD49A, 0x784B, 0xCD1B, 0x8AFE};

/* This is the data structure used with rand() and srand() to generate
	random numbers according to the ANSI C spec.
	pdg - 6/10/86 */

static union {
unsigned long seed;
struct { int sign : 1, v : 15; } hiword;
} randval = 1;

/* This is the structure of a double, so we can access the exponent
	and mantissa sign bits independently without using SANE */

typedef struct {
short	expsign:1,
		exp:15;
long	mansign:1,
		man:31;
long	moreman;
} dbl;


/* This is the structure of the SANE (Standard Apple Numeric Environment)
	environment flags word used in ceil(), floor(), etc. */

typedef struct  {
short unused:1, round:2,
/*flags:5, */ inexact:1, divbyzero:1, overflow:1, underflow:1, invalid:1,
lastround:1, precision:2, halts:5;
} SANEenvword;

/* Temporary save area for SANE global environment flags word */

static SANEenvword SANEstate;

/* Define the location of the SANE environment word in Macintosh memory */

#define	SANEglobalenv	(*((SANEenvword*) 0x0A4A))


/* local function to truncate a double to an integer (works for both old
	and new versions of LightspeedC */

#define NEWLSC	/* if uncommented, removes excess code for new version */

#ifndef NEWLSC

static int trunc(x)
double x;
{
int i;

	SANEstate = SANEglobalenv;
	
	SANEglobalenv.round = TOWARDZERO;

	i = x;

	SANEglobalenv = SANEstate;
	
	return (i);
}
#else
#define	trunc(x)	x
#endif NEWLSC


/* Return the absolute value of the integer X */
#line 0 abs
int abs(x)
int x;
{
	if (x<0) return (-x);
	return (x);
}

/* Return the arc cosine of the double value X */
#line 0 acos
double acos(x)
double x;
{
	if ((x > 1.0)||(x < -1.0))
	{
		errno = EDOM;
		return( 0.0 );
	}

	if (x == -1.0) return ( PI );

	x = (1.0 - x) / (1.0 + x);

	fp68k(&x, FOSQRT);

	x *= 2.0;
	
	return( x );
}

/* Return the arc sine of the double value X */
#line 0 asin
double asin(x)
double x;
{
double y = fabs( x );

	if ( y > 1.0 )
	{
		errno = EDOM;
		return( 0.0 );
	}

	if (y == 1.0)
	{
		y = PI2;

		/* copy sign of x into y */
		
		(*(dbl*) (&y)).mansign = (*(dbl*) (&x)).mansign;

		return( y );
	}
	
	if ( y >= 0.3 ) x /= sqrt( (1.0 - x) * (1.0 + x) );
	else
		if ( y >= C ) x /= sqrt( 1.0 - x * x );

	elems68k( &x, FOATANX );

	return( x );	/* pdg - 6/10/86 - formerly returned y */
}


/* Return the arc tangent of the double value X */
#line 0 atan
double atan(x)
double x;
{
	elems68k( &x, FOATANX );
	return( x );
}


/* Return the arc tangent of the double value of Y divided by X */
#line 0 atan2
double atan2(y,x)
double y, x;
{
double z;
	
	if ( x == 0.0 )
	{
		if ( y == 0.0 )
		{
			errno = EDOM;
			return( 0.0 );
		}
		
		z = PI2;
	}
	else
	{
		z = atan( fabs( y ) / fabs( x ) );
	
		if (x <= 0.0)  z = PI - z;
	}
	
	/* copy sign of y into z */
		
	(*(dbl*) (&z)).mansign = (*(dbl*) (&y)).mansign;

	return (z);
}


/* Round towards positive infinity.
 	pdg - 6/10/86 - complete revision using SANE call */
#line 0 ceil
double ceil(x)
double x;
{
	/* save the state, do the round, restore the state, and return value */

	SANEstate = SANEglobalenv;

	SANEglobalenv.round = UPWARD;

	fp68k( &x, FORTI );

	SANEglobalenv = SANEstate;

	return (x);
}


/* Return the cosine of the double value X */
#line 0 cos
double cos(x)
double x;
{
	elems68k( &x, FOCOSX );
	return( x );
}


/* Return the hyperbolic cosine of the double value X */
#line 0 cosh
double cosh(x)
double x;
{
double y = exp( fabs( x ) );

	if (y == 0.0)
	{
		errno = ERANGE;
		return ( max.plusdouble );
	}
	
	y *= 0.5;
	y +=  y * 0.25;

	return( y );
}

/* Return the value of e raised to the X power */
#line 0 exp
double exp(x)
double x;
{
	elems68k( &x, FOEXPX );
	
	if (SANEglobalenv.overflow) 
	{
		errno = ERANGE;
		return ( max.plusdouble );
	}
		
	return( x );
}


/* Return the absolute value of X */
#line 0 fabs
double fabs(x)
double x;
{
	fp68k( &x, FOABS );
	return( x );
}


/* Round towards negative infinity.
 	pdg - 6/10/86 - complete revision using SANE call vs. improper C hack */
#line 0 floor
double floor(x)
double x;
{
	/* save the state, do the round, restore the state, and return value */

	SANEstate = SANEglobalenv;
	
	SANEglobalenv.round = DOWNWARD;
	
	fp68k( &x, FORTI );
	
	SANEglobalenv = SANEstate;
	
	return (x);
}


/* Return a number such F that k * Y + f == X
	Thanks to Robert J. Murphy of Data Tailor, Inc. for this revision */
#line 0 fmod
double fmod(x,y)
double x, y;
{
double rem = x;

	fp68k( &y, FOABS);
	fp68k( &y, &rem, FOREM);
	
	if ( (x > 0) && (rem < 0)) rem += y;
	else
		if ( (x < 0) && (rem > 0)) rem -= y;
	
	return (rem);
}


/* Return fraction and exponent of X */
#line 0 frexp
double frexp(x,nptr)
double x;
register int *nptr;
{
double y = fabs( x ), z = 2.0;
	
	if (y == 0.0)
	{
		*nptr = 0;
		return( 0.0 );
	}

	elems68k( &y, FOLOG2X );

	y -= (*nptr = trunc(y));

	elems68k( &y, &z, FOPWRY );

	/* scale the result if not between .5 and 1.0 */
	
	if (z >= 1.0)
	{
		(*nptr)++;
		z *= 0.5;
	}
	else
	if (z < 0.5)
	{
		(*nptr)--;
		z *= 2.0;
	}

	/* copy sign of x into z */
	
	(*(dbl*) (&z)).mansign = (*(dbl*) (&x)).mansign;
	
	return( z );
}


/* Return the absolute value of the long number X */
#line 0 labs
long int labs(x)
register long int x;
{
	if ( x < 0 ) return (-x);
	
	return (x);
}


/* Return return the floating point number represented by (X * radix) ^ n */
#line 0 ldexp
double ldexp(x,n)
double x;
int n;
{
	fp68k( &n, &x, FOSCALB );
	return( x );
}


/* Return the natural log of the double value X */
#line 0 log
double log(x)
double x;
{
	if (x <= 0.0)
	{
		errno = EDOM;
		return ( -max.plusdouble );
	}

	elems68k( &x, FOLNX );
	return( x );
}


/* Return the log base 10 of the double value X */
#line 0 log10
double log10(x)
double x;
{
	if (x <= 0.0)
	{
		errno = EDOM;
		return ( -max.plusdouble );
	}
	
	elems68k(&x, FOLOG2X);	/* LOG2 is much faster than LN */
	
	x /= log2of.ten;
	
	return ( x );
}


/* Split X into a fraction and integer such that |X| < 1 */
#line 0 modf
double modf(x,nptr)
double x;
register int *nptr;
{
	if (abs( (*nptr = trunc(x)) ) > fabs( x ))
	{
		if (*nptr > 0) (*nptr)--;
		else
			(*nptr)++;
	}
	
	x -= *nptr;
	
	return( x );
}

/* Return X ^ Y */
#line 0 pow
double pow(x,y)
double x, y;
{
int dummyint;

	if ( (x < 0.0 && (modf(y, &dummyint) != 0)) || (x == 0.0 && y < 0.0) )
	{
		errno = EDOM;
		x = -max.plusdouble;
		goto returnx;
	}
		
	elems68k( &y, &x, FOPWRY );

	if (SANEglobalenv.overflow) 
	{
		errno = ERANGE;
		x = max.plusdouble;
	}

returnx:

	return( x );
}


/* Return a random number in the range 0 .. max int */
#line 0 rand

int rand()
{
	/* pdg - 6/10/86 - ANSI random number generator */
	
	randval.seed = randval.seed * 1103515245 + 12345;
	return randval.hiword.v;
}

/* Return the sine of the double value X */
#line 0 sin
double sin(x)
double x;
{
	elems68k( &x, FOSINX );
	return( x );
}

/* Return the hyperbolic sine of the double value X */
#line 0 sinh
double sinh(x)
double x;
{
double y = fabs(x);

	if (y >= C)
	{
		elems68k( &y, FOEXP1X );
		
		if (SANEglobalenv.overflow)
		{
			errno = ERANGE;
			y = max.plusdouble;
		}
		else
		{
			y += y / ( y + 1.0);
			
			y *= 0.5;
		}
	}
	
	/* copy sign of x into y */
	
	(*(dbl*) (&y)).mansign = (*(dbl*) (&x)).mansign;
	
	return (y);
}


/* Return the square root of the double value X */
#line 0 sqrt
double sqrt(x)
double x;
{
	if (x < 0.0)
	{
		errno = EDOM;
		return( 0.0 );
	}
	
	fp68k(&x, FOSQRT);
	return(x);
}


/* Set the seed of the random number generator to SEED */
#line 0 srand
void srand(seed)
unsigned int seed;
{
	randval.seed = seed;
}

/* Return the tangent of the double value X */
#line 0 tan
double tan(x)
double x;
{
	elems68k( &x, FOTANX );

	if ( SANEglobalenv.invalid || ( x == inf.plusdouble ) )
	{
		errno = ERANGE;
		x = max.plusdouble;
	}

	return(x);
}


/* Return the hyperbolic tangent of the double value X */
#line 0 tanh
double tanh(x)
double x;
{
double y = fabs( x );

	if (y >= C)
	{
		y *= -2.0;
		elems68k( &y, FOEXP1X );
		y = -y / ( y + 2.0 );
	}
	
	(*(dbl*) (&y)).mansign = (*(dbl*) (&x)).mansign;

	return (y);
}