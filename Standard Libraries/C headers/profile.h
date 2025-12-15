
/*
 *  profile.h
 *
 *  Copyright (c) 1992 Symantec Corporation.  All rights reserved.
 *
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void InitProfile(unsigned, unsigned);
void DumpProfile(void);

long VIA_ticks(void);
void start_VIA_timer(void);
void stop_VIA_timer(void);

extern int _profile, _trace;

#ifdef __cplusplus
}
#endif
