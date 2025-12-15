
/*
 *  stddef.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#define _H_stddef

#ifndef NULL
#define NULL		((void *) 0)
#endif

#define offsetof(type, field)	((size_t) &((type *) 0)->field)

typedef long ptrdiff_t;

#ifndef __size_t
#define __size_t
typedef unsigned long size_t;
#endif

#ifndef __wchar_t
#define __wchar_t
typedef char wchar_t;
#endif
