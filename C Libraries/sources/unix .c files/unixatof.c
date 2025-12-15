/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#include "unix.h"
#include "sane.h"
#include "MacTypes.h"

double atof(s)
char *s;

{

	Decimal	_decimal_;
	int		index=0;
	Boolean	 read_error;
	double	x;
	
	
		CStr2Dec(s,&index,&_decimal_,&read_error);
		fp68k(&_decimal_,&x,FFEXT|FOD2B);
		return(x);
}