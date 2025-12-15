/*
	_std_decode - numeric string decoder

	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved.

*/

#define	isdigit(x)	(((x)<='9') && ((x)>='0'))

int _std_decode(string)
register char **string;	/* variable argument will be adjusted */
{
register int number = 0;
register char *fast_ptr = *string;	/* dereference ptr & cache it */

	while (isdigit(*fast_ptr))
	{
		number = 10 * number + *fast_ptr - '0';
		fast_ptr++;
	}
	
	*string = fast_ptr;		/* store back the resulting ptr */
	
	return(number);
}

