
/*
 *  math.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "math.h"
#include "errno.h"
#include <SANE.h>


	/*  global constants (defined in float.h and math.h)  */

short __FLT_MAX[] = { 0x7F7F, 0xFFFF };
short __FLT_MIN[] = { 0x0080, 0x0000 };
short __FLT_EPSILON[] = { 0x3400, 0x0000 };

short __DBL_MAX[] = { 0x7FFE, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF };
short __DBL_MIN[] = { 0x0000, 0x8000, 0x0000, 0x0000, 0x0000 };
short __DBL_EPSILON[] = { 0x3FC0, 0x8000, 0x0000, 0x0000, 0x0000 };

short __HUGE_VAL[] = { 0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000 };


	/*  local constants  */

static short NegInf[] = { 0xFFFF, 0x0000, 0x0000, 0x0000, 0x0000 };
#define NegInf		(* (double *) NegInf)
#define Inf			HUGE_VAL

static short Threshold[] = { 0x3FDE, 0x8000, 0x0000, 0x0000, 0x0000 };
#define Threshold	(* (double *) Threshold)

static double Zero = 0.0;
static double One = 1.0;
static double Two = 2.0;
static double MinusOne = -1.0;
static double MinusTwo = -2.0;
static double PointFive = 0.5;
static double PointTwoFive = 0.25;
static double Pi = 3.14159265358979323846;
static double Log2Ten = 3.321928094887362348;


	/*  environmental control  */

static short env;

#define Reset()				{ fp68k(&env, FPROCENTRY); }
#define RoundUp()			{ env = 0x2000; fp68k(&env, FSETENV); }
#define RoundDown()			{ env = 0x4000; fp68k(&env, FSETENV); }


	/*  error checking  */

#define DomainCheck(test, result)					\
	if (test) {										\
		errno = EDOM;								\
		return(result);								\
	}

#define RangeCheck(target, result)					\
	if ((fp68k(&env, FGETENV), env) & 0x0F00) {		\
		errno = ERANGE;								\
		target = result;							\
	}


/*
 *  xfersign - transfer sign of a value
 *
 */

static void
xfersign(double *xp, register double *yp)
{
	* (short *) yp &= 0x7FFF;
	if (* (short *) xp < 0)
		* (short *) yp |= 0x8000;
}


/* ---------- trigonometric functions ---------- */


/*
 *  acos - inverse circular cosine
 *
 */

double acos(x)
double x;
{
	DomainCheck(x > One || x < MinusOne, Zero);
	return(Two * atan(sqrt((One - x) / (One + x))));
}


/*
 *  asin - inverse circular sine
 *
 */

double asin(x)
double x;
{
	double y = fabs(x);

	DomainCheck(y > One, Zero);
	if (y > PointFive) {
		y = One - y;
		y = Two * y - y * y;
	}
	else
		y = One - y * y;
	return(atan(x / sqrt(y)));
}


/*
 *  atan - inverse circular tangent
 *
 */

double atan(x)
double x;
{
	elems68k(&x, FATANX);
	return(x);
}


/*
 *  atan2 - inverse circular tangent (y/x)
 *
 */

double atan2(y, x)
double y, x;
{
	double z;

	DomainCheck(x == 0 && y == 0, Zero);
	z = atan(fabs(y / x));
	if (x < 0)
		z = Pi - z;
	xfersign(&y, &z);
	return(z);
}


/*
 *  cos - circular cosine
 *
 */

double cos(x)
double x;
{	
	elems68k(&x, FCOSX);
	return(x);
}


/*
 *  sin - circular sine
 *
 */

double sin(x)
double x;
{
	elems68k(&x, FSINX);
	return(x);
}


/*
 *  tan - circular tangent
 *
 */

double tan(x)
double x;
{
	Reset();
	elems68k(&x, FTANX);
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
	x = PointFive * exp(fabs(x));
	x += PointTwoFive / x;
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
	double y = fabs(x);
	
	if (y > Threshold) {
		Reset();
		elems68k(&y, FEXP1X);
		y += y / (y + One);
		y *= PointFive;
		RangeCheck(y, Inf);
	}
	xfersign(&x, &y);
	return(y);
}


/*
 *  tanh - hyperbolic tangent
 *
 */

double tanh(x)
double x;
{
	double y = fabs(x);

	if (y > Threshold) {
		y *= MinusTwo;
		elems68k(&y, FEXP1X);
		y /= y + Two;
	}
	xfersign(&x, &y);
	return(y);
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
	elems68k(&x, FEXPX);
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
register int *nptr;
{
	double y = fabs(x), z = Two;
	
	if (y == 0) {
		*nptr = 0;
		return(Zero);
	}
	elems68k(&y, FLOG2X);
	y -= *nptr = y;
	elems68k(&y, &z, FXPWRY);
	if (z >= One) {
		z *= PointFive;
		++*nptr;
	}
	else if (z < PointFive) {
		z += z;
		--*nptr;
	}
	xfersign(&x, &z);
	return(z);
}


/*
 *  ldexp - combine fraction/exponent into a floating number
 *
 */

double ldexp(x, n)
double x;
int n;
{
	Reset();
	fp68k(&n, &x, FSCALBX);
	RangeCheck(x, Inf);
	return(x);
}


/*
 *  log - natural logarithm
 *
 */

double log(x)
double x;
{
	DomainCheck(x < 0, NegInf);
	Reset();
	elems68k(&x, FLNX);
	RangeCheck(x, NegInf);
	return(x);
}


/*
 *  log10 - logarithm base 10
 *
 */

double log10(x)
double x;
{
	DomainCheck(x < 0, NegInf);
	Reset();
	elems68k(&x, FLOG2X);	/* LOG2 is much faster than LN */
	x /= Log2Ten;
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
	*nptr = x;
	fp68k(nptr, FTINTX);
	return(x - *nptr);
}


/* ---------- power functions ---------- */


/*
 *  pow - exponentiation
 *
 */

double pow(x, y)
double x, y;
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
		DomainCheck(modf(y, &y), NegInf);
		x = -x;
		odd = fmod(y, Two);
	}
	Reset();
	elems68k(&y, &x, FXPWRY);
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
	fp68k(&x, FSQRTX);
	return(x);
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
	fp68k(&x, FRINTX);
	Reset();
	return(x);
}


/*
 *  fabs - absolute value
 *
 */

double fabs(x)
double x;
{
	fp68k(&x, FABSX);
	return(x);
}


/*
 *  floor - round down to an integer
 *
 */

double floor(x)
double x;
{
	RoundDown();
	fp68k(&x, FRINTX);
	Reset();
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
double x, y;
{
	double z = x;

	DomainCheck(y == 0, Zero);
	fp68k(&y, FABSX);
	fp68k(&y, &z, FREMX);
	if (x > 0 && z < 0)
		z += y;
	else if (x < 0 && z > 0)
		z -= y;
	return(z);
}
