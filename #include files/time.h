/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. 	*/

#ifndef _timeh_
#define	_timeh_

typedef struct  tm {
	int     tm_sec;
	int     tm_min;
	int     tm_hour;
	int     tm_mday;
	int     tm_mon;
	int     tm_year;
	int     tm_wday;
	int     tm_yday;
	int     tm_isdst;
} tm;

struct tm *gmtime();
struct tm *localtime();
char *ctime();
char *asctime();
unsigned long time();
extern char *tzname[];

#endif