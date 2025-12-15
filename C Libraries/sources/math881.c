
/*
 *  math881.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#define _NOINTRINSICS_
#include "math.h"
#include "errno.h"


	/*  global constants (defined in float.h and math.h)  */

short __FLT_MAX[] = { 0x7F7F, 0xFFFF };
short __FLT_MIN[] = { 0x0080, 0x0000 };
short __FLT_EPSILON[] = { 0x3400, 0x0000 };

short __DBL_MAX[] = { 0x7FFE, 0x0000, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF };
short __DBL_MIN[] = { 0x0000, 0x0000, 0x8000, 0x0000, 0x0000, 0x0000 };
short __DBL_EPSILON[] = { 0x3FC0, 0x0000, 0x8000, 0x0000, 0x0000, 0x0000 };

short __HUGE_VAL[] = { 0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 };


	/*  local constants  */

static short NegInf[] = { 0xFFFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 };
#define NegInf		(* (double *) NegInf)
#define Inf			HUGE_VAL

static double Zero = 0.0;
static double One = 1.0;
static double Two = 2.0;
static double Pi = 3.14159265358979323846;


	/*  68881 unary ops  */
	
double _getexp(double) : 0x1E;
double _getman(double) : 0x1F;
double _intrz(double) : 0x03;
double _int(double) : 0x01;


	/*  environmental control  */

#define RoundUp()									\
	asm {											\
		moveq	#0x30,d0							\
		fmove.l	d0,fpcr								\
	}

#define RoundDown()									\
	asm {											\
		moveq	#0x20,d0							\
		fmove.l	d0,fpcr								\
	}

#define RoundNormal()								\
	asm {											\
		moveq	#0,d0								\
		fmove.l	d0,fpcr								\
	}


	/*  error checking  */

#define DomainCheck(test, result)					\
	if (test) {										\
		errno = EDOM;								\
		return(result);								\
	}

#define Reset()										\
	asm {											\
		moveq	#0,d0								\
		fmove.l	d0,fpsr								\
	}

#define RangeCheck(target, result)					\
	asm {											\
		fmove.l	fpsr,d0								\
		andi.b	#0xF0,d0							\
		beq.s	@ok									\
	}												\
	errno = ERANGE;									\
	target = result;								\
ok:


/* ---------- trigonometric functions ---------- */


/*
 *  acos - inverse circular cosine
 *
 */

double acos(x)
double x;
{
	DomainCheck(_fabs(x) > One, Zero);
	return(_acos(x));
}


/*
 *  asin - inverse circular sine
 *
 */

double asin(x)
double x;
{
	DomainCheck(_fabs(x) > One, Zero);
	return(_asin(x));
}


/*
 *  atan - inverse circular tangent
 *
 */

double atan(x)
double x;
{
	return(_atan(x));
}


/*
 *  atan2 - inverse circular tangent (y/x)
 *
 */

double atan2(y, x)
register double y, x;
{
	register double z;

	DomainCheck(x == 0 && y == 0, Zero);
	z = _atan(y / x);
	if (x < 0) {
		if (y < 0)
			z -= Pi;
		else
			z += Pi;
	}
	return(z);
}


/*
 *  cos - circular cosine
 *
 */

double cos(x)
double x;
{	
	return(_cos(x));
}


/*
 *  sin - circular sine
 *
 */

double sin(x)
double x;
{
	return(_sin(x));
}


/*
 *  tan - circular tangent
 *
 */

double tan(x)
double x;
{
	Reset();
	x = _tan(x);
	RangeCheck(x, Inf);
	return(x);
}


/* ---------- hyperbolic functions ---------- */


/*
 *  cosh - hyperbolic cosine
 *
 */

double cosh(x)
double x;
{
	Reset();
	x = _cosh(x);
	RangeCheck(x, Inf);
	return(x);
}


/*
 *  sinh - hyperbolic sine
 *
 */

double sinh(x)
double x;
{
	Reset();
	x = _sinh(x);
	RangeCheck(x, Inf);
	return(x);
}


/*
 *  tanh - hyperbolic tangent
 *
 */

double tanh(x)
double x;
{
	return(_tanh(x));
}


/* ---------- exponential and logarithmic functions ---------- */


/*
 *  exp - exponential function
 *
 */

double exp(x)
double x;
{
	Reset();
	x = _exp(x);
	RangeCheck(x, Inf);
	return(x);
}


/*
 *  frexp - split floating number into fraction/exponent
 *
 *  This computes a value z, where 0.5 <= fabs(z) < 1.0, and an integer n such
 *  that z*(2^n) == x.
 *
 */

double frexp(x, nptr)
double x;
int *nptr;
{
	if (x == 0) {
		*nptr = 0;
		return(Zero);
	}
	*nptr = 1 + (int) _getexp(x);
	return(_getman(x) / Two);
}


/*
 *  ldexp - combine fraction/exponent into a floating number
 *
 */

double ldexp(x, n)
register double x;
register int n;
{
	Reset();
	asm {
		fscale.w  n,x
	}
	RangeCheck(x, Inf);
	return(x);
}


/*
 *  log - natural logarithm
 *
 */

double log(x)
register double x;
{
	DomainCheck(x < 0, NegInf);
	Reset();
	x = _log(x);
	RangeCheck(x, NegInf);
	return(x);
}


/*
 *  log10 - logarithm base 10
 *
 */

double log10(x)
register double x;
{
	DomainCheck(x < 0, NegInf);
	Reset();
	x = _log10(x);
	RangeCheck(x, NegInf);
	return(x);
}


/*
 *  modf - split a floating number into fraction/integer
 *
 */

double modf(x, nptr)
double x;
register double *nptr;
{
	*nptr = _intrz(x);
	return(x - *nptr);
}


/* ---------- power functions ---------- */


/*
 *  pow - exponentiation
 *
 */

double pow(x, y)
register double x, y;
{
	int odd = 0;
	double z;
	
	if (x == 0) {
		DomainCheck(y <= 0, NegInf);
		return(Zero);
	}
	if (y == 0)
		return(One);
	if (x < 0) {
		DomainCheck(_modf(y, &z), NegInf);
		x = -x;
		odd = _fmod(y, Two);
	}
	Reset();
	x = _exp(y * _log(x));
	RangeCheck(x, Inf);
	return(odd ? -x : x);
}


/*
 *  sqrt - square root
 *
 */

double sqrt(x)
double x;
{
	DomainCheck(x < 0, Zero);
	return(_sqrt(x));
}


/* ---------- misc functions ---------- */


/*
 *  ceil - round up to an integer
 *
 */

double ceil(x)
double x;
{
	RoundUp();
	x = _int(x);
	RoundNormal();
	return(x);
}


/*
 *  fabs - absolute value
 *
 */

double fabs(x)
double x;
{
	return(_fabs(x));
}


/*
 *  floor - round down to an integer
 *
 */

double floor(x)
double x;
{
	RoundDown();
	x = _int(x);
	RoundNormal();
	return(x);
}


/*
 *  fmod - remainder function
 *
 *  This computes a value z, with the same sign as x, such that for some
 *  integer k, k*y + z == x.
 *
 */

double fmod(x, y)
register double x, y;
{
	DomainCheck(y == 0, Zero);
	asm {
		fmod.x	y,x
	}
	return(x);
}
