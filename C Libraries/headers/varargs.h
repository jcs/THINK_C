
/*
 *  varargs.h
 *
 *  Copyright (c) 1991 Symantec Corporation.  All rights reserved.
 *
 */

#pragma once

typedef void *va_list;

#define va_dcl					int va_alist;
#define va_start(p)				p = (va_list) &va_alist
#define va_arg(p, type)			*(* (type **) &p)++
#define va_end(p)
