/*
	Routines for LightspeedC

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.

			This file contains:

						fputc, fputs, puts
*/

#include "fopenw.h"

#ifndef _FileMgr_
#include "FileMgr.h"
#endif

extern Boolean _echo;

/*
 This file contains  fputc, fputs, puts, cputs
*/

static StdwsaveRecord saverec;


#line 0 cputs()
void cputs(s)
register char *s;
{
	stdwsave(stdout, &saverec);
	
	while (*s)
	{
		putch(*s);
		s++;
	}
	
	stdwrestore(stdout, &saverec);
}


#line 0 fputc()
int	fputc(c,who)

	register unsigned char c;
	register FILE *who;

{
	ioParam	pb;			/* my parameter block for PB's	*/

	if (who->StdStream)
	{
		stdwsave(who, &saverec);
		putch(c);				/* put char directly to the screen	*/
		stdwrestore(who, &saverec);
		return(c);			/* never an error on fputc(stdout).	*/
	}

	if ((!who)||(!who->InUse)||(!who->wr))	/* error if file not open	*/
		{
		if (!who->wr)
			errno = who->last_error = wrPermErr; /* write perm error */
		else
			errno = fnOpnErr;	/* file not open */
		return(EOF);
	}


	if (who->fpos>(BUFSIZ-1))
		if (write_to_buffer(who))
			return(EOF);
	*(who->filebuf + who->fpos++) =(unsigned char) ((!who->binary) && (c == '\n'))?'\r':c;
	who->mod = true;
return(c);
}



#line 0 fputs
int	fputs(s,who)

	register char *s;
	register FILE *who;

{
	register unsigned char c;

	if ((!who)||(!who->InUse)||(!who->wr))	/* error if file not open	*/
	{
		if (!who->wr)
			errno = who->last_error = wrPermErr; /* write perm error */
		else
			errno = fnOpnErr;	/* file not open */
		return(EOF);
	}

	if (who->StdStream)
	{
		cputs(s);
		return(0);
	}


	while (c = *s++)
		if (fputc(c,who) != c)
			return(EOF);

	return(0);	/* Its ok */

}


#line 0 puts
int puts(s)
	register char *s;
{
	if (stdout->StdStream)
	{
		if (stdout->wr == false)
			{
			errno = stdout->last_error = wrPermErr;
			return(EOF);
		}

		cputs(s);
		cputs("\n");
		return(0);
	}


	if(fputs(s,stdout) == EOF)
		return(EOF);

	if(fputc('\n',stdout) != '\n')
		return(EOF);

	return(0);
}




