
/*
 *  float.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#define _H_float

#define FLT_ROUNDS			1
#define FLT_RADIX			2

#define FLT_MANT_DIG		24
#define DBL_MANT_DIG		64
#define LDBL_MANT_DIG		64

#define FLT_DIG				6
#define DBL_DIG				18
#define LDBL_DIG			18

#define FLT_MIN_EXP			(-125)
#define DBL_MIN_EXP			(-16382)
#define LDBL_MIN_EXP		(-16382)

#define FLT_MIN_10_EXP		(-37)
#define DBL_MIN_10_EXP		(-4931)
#define LDBL_MIN_10_EXP		(-4931)

#define FLT_MAX_EXP			128
#define DBL_MAX_EXP			16384
#define LDBL_MAX_EXP		16384

#define FLT_MAX_10_EXP		38
#define DBL_MAX_10_EXP		4932
#define LDBL_MAX_10_EXP		4932

extern short __FLT_MAX[], __DBL_MAX[];
#define FLT_MAX				(* (float *) __FLT_MAX)
#define DBL_MAX				(* (double *) __DBL_MAX)
#define LDBL_MAX			DBL_MAX

extern short __FLT_EPSILON[], __DBL_EPSILON[];
#define FLT_EPSILON			(* (float *) __FLT_EPSILON)
#define DBL_EPSILON			(* (double *) __DBL_EPSILON)
#define LDBL_EPSILON		DBL_EPSILON

extern short __FLT_MIN[], __DBL_MIN[];
#define FLT_MIN				(* (float *) __FLT_MIN)
#define DBL_MIN				(* (double *) __DBL_MIN)
#define LDBL_MIN			DBL_MIN
