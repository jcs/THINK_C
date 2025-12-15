/*
	Routines for LightspeedCª

	This file contains fwrite and fread.

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.

	pdg - 6/20/86 - add capability for unix file i/o transfers >32K bytes
					add support for .AOut, .BOut device drivers
*/

#ifndef _stdioh_
#include "stdio.h"
#endif

#ifndef _FileMgr_
#include "FileMgr.h"
#endif

#ifndef	_SerialDvr_
#include "SerialDvr.h"
#endif

int	write_to_buffer();
int	read_into_buffer();

long	actcount_;	/* used to return actual # bytes read using open() */


Boolean _unsignedbytes = false;	/* added to allow unsigned read() and
									write() from unix library to use
									stdio and still function correctly */

#line 0 fwrite()
int	fwrite(ptr,size,count,who)
	register char *ptr;
	register unsigned size;
	register int count;
	register FILE *who;
{
	register long	n, m;
	
	actcount_ = 0;
	
	
	if (_unsignedbytes)
	{	_unsignedbytes = false;	/* reset */
		m = n = (long)size * (long)((unsigned)count);
	}		
	else
	{
		if (count < 0)
			return(0);

		m = n = (long)size*count;			
	}
	
	if (who->wr == false)	/* error if no write permission */
		{
		errno = who->last_error = wrPermErr;
		return(0);
	}

	if((!who)||(!who->InUse))	/* error if file not open	*/
		{
		errno = fnOpnErr;		/* errno = file not open	*/
		return(0);
	}

	if (who->StdStream)
		{
		while (--n>=0 && ((fputc(*ptr,who)) == *ptr++));	/* keep going till EOF or 	*/
			actcount_ = (int)n;
			return((int)(m/size));
	}

	for (n=0; n<m; ++n)
		{
		if (who->fpos>(BUFSIZ-1))
			if (write_to_buffer(who))
				{
				actcount_ = (int)n;
				return(0);
			}

		*(who->filebuf + who->fpos++) = ((!who->binary) && (*ptr == '\n'))?'\r':*ptr;
		ptr++;
		who->mod = true;
	}

	actcount_ = (int)n;
	
	/* if .AOut or .Bout serial drivers, then flush now */

	if ((who->refnum == AoutRefNum) || (who->refnum == BoutRefNum))
		if (write_to_buffer(who))
			return(0);

	return((int)(n/size));	/* ..otherwise return # bytes written */
}




#line 0 fread()
int	fread(ptr,size,count,who)

	register char *ptr;
	register unsigned size;
	register int count;
	register FILE *who;

{
	register long n;
	register int c;
	register long m;

	actcount_ = 0;

	if (_unsignedbytes)
	{	_unsignedbytes = false;	/* reset */
		n = (long)size * (long)((unsigned)count);
	}		
	else
	{
		if (count<0)
			return(0);
	
		n = (long)size*count;
	}
	
	if((!who)||(!who->InUse))	/* error if file not open	*/
		{
		errno = fnOpnErr;		/* errno = file not open	*/
		return(0);
	}

	if(!who->rd)	/* check for read permission */
		{
		errno = who->last_error = permErr;
		return(0);
	}

	if (who->StdStream)
		{
		while (--n>=0 && (c=fgetc(who))!= EOF)	/* keep going till EOF or 	*/
			*ptr++ = c;			/* placing character into buffer	*/
		actcount_ = count * size;
		return(count);
	}
	
	for (m=0; m<n; m++)
		{
		if (who->fpos>=who->inbuf)
			{
			if (c = read_into_buffer(who))
				if (c != eofErr)
					{
					actcount_ = (int)m;
					errno = who->last_error = c;
					return(0);
				}
				if(who->inbuf == 0) /* if the buffer is empty then ... */
					{
					errno = who->last_error = (c?c:eofErr);
					actcount_ = (int)m;
					return((int)(m/size));  /* 27-Feb-86 */
				}
		}
		c = *(who->filebuf + who->fpos++);
		if ((!who->binary)&&(c == '\r'))
			c = '\n';
		*ptr++ = c;
	}

	actcount_ = (int)m;
	return(count);
}

