
/*
 *  size_t.h
 *
 *  Copyright (c) 1992 Symantec Corporation.  All rights reserved.
 *
 */

#pragma once

#if __SC__
typedef unsigned size_t;
#else
typedef unsigned long size_t;
#endif
