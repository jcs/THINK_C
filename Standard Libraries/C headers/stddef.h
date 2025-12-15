
/*
 *  stddef.h
 *
 *  Copyright (c) 1992 Symantec Corporation.  All rights reserved.
 *
 */

#pragma once

#ifdef __cplusplus
#define NULL		0
#else
#define NULL		((void *) 0)
#endif

#define offsetof(type, field)	((size_t) &((type *) 0)->field)

typedef long ptrdiff_t;
#include "size_t.h"
#include "wchar_t.h"

#ifdef __cplusplus
inline void *operator new(size_t s, void *at) { return at; }
#endif
