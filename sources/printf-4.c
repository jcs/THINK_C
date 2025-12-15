/*
	printf routines for LightspeedCª

	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved.
	
	allows echoing the output of console window to printer

*/

#ifndef _stdioh_
#include "stdio.h"
#endif

#ifndef	_MacTypes_
#include "MacTypes.h"
#endif


/* some less than famous Mac globals */

#define	SPPrint	(*((char*) 0x207))
#define	PortBUse (*((char*) 0x291))

void (*_echo_to_printer_)() = 0;	/* global Echo call variable for printer */

static FILE *printfile;

static void send_printer(c)
char c;
{
	fputc(c, printfile);
}

int Echo_to_Printer(wantecho)
Boolean wantecho;
{
register char *p;

	/* printer mode may already be set up to be what they want */
	
	if (_echo_to_printer_ && wantecho) return (0);
	
	if (wantecho)
	{
		/* activate printer copying from console */
		
		/* if printer port number is non-zero, port A is implied */
		
		if (SPPrint) p = ".AOut";
		else
			/* well, check to see if port B is in use by AppleTalk,
				indicated by a greater than zero value */
		
			if (PortBUse < 0) p = ".BOut";
			else
				/* ran out of ports to check */
				return (EOF);
	
		/* set to binary mode if we are opening a device driver,
			so output directed to a printer gets proper linefeeds */
		
		if (!(printfile = fopen(p, "wb"))) return (EOF);
		
		_echo_to_printer_ = send_printer;
	}
	else
	{
		/* deactivate printer copying from console */
		
		_echo_to_printer_ = 0;
		
		fclose(printfile);
	}
	
	return (0);
}
	
