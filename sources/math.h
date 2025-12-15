/****************************************************************************

	Standard math library header for LightspeedCª.

	(C) Copyright 1986 THINK Technologies, Inc.  All rights reserved.

*****************************************************************************/

#ifndef	_math_

	#define	_math_							/* show symbols defined	*/
	double	acos();
	double	asin();
	double	atan();
	double	atan2();
	double	ceil();
	double	cos();
	double	cosh();
	double	exp();
	double	fabs();
	double	floor();
	double	fmod();
	double	frexp();
	long	labs();
	double	ldexp();
	double	log();
	double	log10();
	double	modf();
	double	pow();
	double	sin();
	double	sinh();
	double	sqrt();
	double	tan();
	double	tanh();

	#define	PI		(3.14159265358979323846)
	#define	PI2		(1.57079632679489661923)
	#define	PI4		(0.78539816339744830966)

	#define	E		(2.71828182845904523536)

	typedef enum{
					EDOM=33,
					ERANGE=34
				};

extern	int	errno;	/* actually defined in stdio */

#endif
