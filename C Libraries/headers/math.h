
/*
 *  math.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#define _H_math

#undef _MC68881_
#if sizeof(double) == 12
#define _MC68881_
#endif

extern short __HUGE_VAL[];
#define HUGE_VAL			(* (double *) __HUGE_VAL)

#ifdef _SANE_

#undef _NOINTRINSICS_
#define _NOINTRINSICS_

#else

double atan(double);
double cos(double);
double exp(double);
double fabs(double);
double log(double);
double sin(double);
double sqrt(double);
double tan(double);

#endif _SANE_

double acos(double);
double asin(double);
double atan2(double, double);
double ceil(double);
double cosh(double);
double floor(double);
double fmod(double, double);
double frexp(double, int *);
double ldexp(double, int);
double log10(double);
double modf(double, double *);
double pow(double, double);
double sinh(double);
double tanh(double);

#ifdef _MC68881_

double _acos(double)	: 0x1C;
double _asin(double)	: 0x0C;
double _atan(double)	: 0x0A;
double _cos(double)		: 0x1D;
double _cosh(double)	: 0x19;
double _exp(double)		: 0x10;
double _fabs(double)	: 0x18;
double _log(double)		: 0x14;
double _log10(double)	: 0x15;
double _sin(double)		: 0x0E;
double _sinh(double)	: 0x02;
double _sqrt(double)	: 0x04;
double _tan(double)		: 0x0F;
double _tanh(double)	: 0x09;

#define _atan2(x, y)	atan2(x, y)
#define _ceil(x)		ceil(x)
#define _floor(x)		floor(x)
#define _fmod(x, y)		fmod(x, y)
#define _frexp(x, y)	frexp(x, y)
#define _ldexp(x, y)	ldexp(x, y)
#define _modf(x, y)		modf(x, y)
#define _pow(x, y)		pow(x, y)

#ifndef _NOINTRINSICS_

#define atan(x)			_atan(x)
#define cos(x)			_cos(x)
#define fabs(x)			_fabs(x)
#define sin(x)			_sin(x)
#define tanh(x)			_tanh(x)

#ifdef _NOERRORCHECK_

#define acos(x)			_acos(x)
#define asin(x)			_asin(x)
#define cosh(x)			_cosh(x)
#define exp(x)			_exp(x)
#define log(x)			_log(x)
#define log10(x)		_log10(x)
#define sinh(x)			_sinh(x)
#define sqrt(x)			_sqrt(x)
#define tan(x)			_tan(x)

#endif _NOERRORCHECK_

#endif _NOINTRINSICS_

#endif _MC68881_
