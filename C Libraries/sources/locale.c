
/*
 *  locale.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "locale.h"
#include "limits.h"
#include "string.h"


static struct lconv lconv = {
	".", "", "", "", "", "", "", "", "", "",
	CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
	CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
};


char *
setlocale(category, locale)
int category;
char *locale;
{
	if (locale && strcmp(locale, "C") && strcmp(locale, ""))
		return(NULL);
	return("C");
}


struct lconv *
localeconv()
{
	return(&lconv);
}


int
strcoll(s1, s2)
char *s1, *s2;
{
	return(strcmp(s1, s2));
}


size_t
strxfrm(s1, s2, n)
char *s1, *s2;
size_t n;
{
	strncpy(s1, s2, n);
	return(strlen(s2));
}
