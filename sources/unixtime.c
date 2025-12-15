/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#include	"stdio.h"
#include "time.h"

#ifndef	_ctypeh_
#include	"ctype.h"
#endif

#ifndef	_OSUtil_
#include "OSUtil.h"
#endif

#ifndef	_IntlPkg_
#include "IntlPkg.h"
#endif

/* The Macintosh keeps a raw seconds count that begins at
	00:00:00 January 1, 1904 local time,
	UNIX uses 00:00:00 January 1, 1970 GMT */

/* seconds difference between EST & GMT time zones */
#define GMTzonedif	(5*60*60)

#define	TMacbaseyr	1904
#define	TUNIXbaseyr	1970

/* number of leap days between the two years -- Mac base was a leap year! */
#define	TLpD	((TUNIXbaseyr-TMacbaseyr-1)/4)

/* TimeBaseDif is the number of seconds between Mac and UNIX time (GMT) */
#define TimeBaseDif	((((TUNIXbaseyr-TMacbaseyr)*365)+TLpD)*24*60*60)

/* global variables for time computations */

long timezone = GMTzonedif;	/* difference between GMT & local time */

int daylight = 0;			/* daylight savings time flag */

char *tzname[2] = {"EST", "EDT"};	/* names of time zones */

#line 0 time

/* This routine returns the time since Jan 1, 1970 00:00:00 GMT */

unsigned long time(clock)
unsigned long *clock;
{
unsigned long GMTtimenow = Time-TimeBaseDif+timezone;

	if (clock)
		*clock = GMTtimenow;
		
	return (GMTtimenow);
}

#line 0 ctime

char *ctime(clock)
register unsigned long *clock;
{
static char timebuffer[26];
register char *tp;
DateTimeRec MacTimeRec;
register Intl1Hndl myHndl;
register int i;	

	Secs2Date((clock?(*clock+TimeBaseDif):(Time+timezone)),&MacTimeRec);
	
	myHndl = (Intl1Hndl)IUGetIntl(1);
	tp = timebuffer;
	
	for (i=1; i<4; i++)
		*tp++ = (*myHndl)->days[MacTimeRec.dayOfWeek-1][i]; /* make day of week */
	*tp++ = ' ';

	for (i=1; i<4; i++)
		*tp++ = (*myHndl)->months[MacTimeRec.month-1][i]; /* make month */
	*tp++ = ' ';

	sprintf(tp,"%02d ",MacTimeRec.day); /* now put in day of month */
	tp += 3;
	
	sprintf(tp,"%02d:%02d:%02d %d\n",MacTimeRec.hour,MacTimeRec.minute,MacTimeRec.second,MacTimeRec.year);

	return(timebuffer);
}

#line 0 localtime

struct tm *localtime(clock)
register unsigned long *clock;
{
DateTimeRec MacTimeRec;
static struct tm UnixTimeRec;
register int dayofyear=0, i;

	Secs2Date(clock?(*clock+TimeBaseDif-timezone):Time,&MacTimeRec);

	UnixTimeRec.tm_sec	= (MacTimeRec.second);
	UnixTimeRec.tm_min	= (MacTimeRec.minute);
	UnixTimeRec.tm_hour	= (MacTimeRec.hour);
	UnixTimeRec.tm_mday	= (MacTimeRec.day);
	UnixTimeRec.tm_mon	= (MacTimeRec.month-1);	/* UNIX uses 0-11 not 1-12 */
	UnixTimeRec.tm_year	= (MacTimeRec.year-1900);
	UnixTimeRec.tm_wday	= (MacTimeRec.dayOfWeek-1); /* UNIX uses 0-6 not 1-7 */

	for(i=0; i<UnixTimeRec.tm_mon; i++)
	{
	static char monthdays[11] = {31,28,31,30,31,30,31,31,30,31,30};

		/* check for leap year in Feb */
		if ((i==1) && !(MacTimeRec.year % 4) && !(MacTimeRec.year % 100))
			dayofyear++;
			
		dayofyear += monthdays[i];
	}
	
	UnixTimeRec.tm_yday = (dayofyear + MacTimeRec.day-1);

	UnixTimeRec.tm_isdst = daylight;

	return(&UnixTimeRec);

}

#line 0 gmtime

struct tm *gmtime(clock)
unsigned long *clock;
{
unsigned long temp = (clock?(*clock+timezone):(Time-TimeBaseDif+timezone));

	return (localtime(&temp));
}

#line 0 asctime

char *asctime(UnixTimeRecp)
register struct tm *UnixTimeRecp;
{
unsigned long clock;
DateTimeRec MacTimeRec;

	MacTimeRec.second=UnixTimeRecp->tm_sec;
	MacTimeRec.minute = UnixTimeRecp->tm_min;
	MacTimeRec.hour = UnixTimeRecp->tm_hour;
	MacTimeRec.day = UnixTimeRecp->tm_mday;
	MacTimeRec.month = UnixTimeRecp->tm_mon+1;	/* UNIX uses 0-11 not 1-12 */
	MacTimeRec.year = UnixTimeRecp->tm_year+1900;
	MacTimeRec.dayOfWeek = UnixTimeRecp->tm_wday+1; /* UNIX uses 0-6 not 1-7 */

	Date2Secs(&MacTimeRec, &clock);
	
	clock -= TimeBaseDif;	/* convert to UNIX GMT time */

	return (ctime(&clock));
	
}
