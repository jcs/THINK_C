
/*
 *  time.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#define _H_time

#define CLOCKS_PER_SEC		60

#ifndef NULL
#define NULL		((void *) 0)
#endif

typedef unsigned long clock_t;
typedef unsigned long time_t;

#ifndef __size_t
#define __size_t
typedef unsigned long size_t;
#endif

struct tm {
	int				tm_sec;
	int				tm_min;
	int				tm_hour;
	int				tm_mday;
	int				tm_mon;
	int				tm_year;
	int				tm_wday;
	int				tm_yday;
	int				tm_isdst;
};

clock_t clock(void);
double difftime(time_t, time_t);
time_t mktime(struct tm *);
time_t time(time_t *);

char *asctime(struct tm *);
char *ctime(time_t *);
struct tm *gmtime(time_t *);
struct tm *localtime(time_t *);
size_t strftime(char *, size_t, char *, struct tm *);
