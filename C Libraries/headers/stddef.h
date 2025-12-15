
/*
 *  stddef.h
 *
 *  Copyright (c) 1991 Symantec Corporation.  All rights reserved.
 *
 */

#pragma once

#define NULL		((void *) 0)

#define offsetof(type, field)	((size_t) &((type *) 0)->field)

typedef long ptrdiff_t;
#include "size_t.h"
#include "wchar_t.h"
