
/*
 *  stdarg.h
 *
 *  Copyright (c) 1991 Symantec Corporation.  All rights reserved.
 *
 */

#pragma once

typedef void *va_list;

#define __va(arg)				&arg + 1
#define va_start(p, arg)		p = __va(arg)
#define va_arg(p, type)			*(* (type **) &p)++
#define va_end(p)
