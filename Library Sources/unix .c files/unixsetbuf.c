/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#ifndef	_stdioh_
#include	"stdio.h"
#endif

#ifndef _MacTypes_
#include "MacTypes.h"
#endif

#line 0 setbuf

int setbuf(fp,buf)
register FILE *fp;
char *buf;
{
	if (fp -> window) return(0);
	
	if (buf == NULL)
		return(setnbuf(fp));
		
	if (! fp->user_buf)
		{
		if (fp->filebuf)
			DisposPtr(fp->filebuf);
		fp->user_buf = true;
	}
	
	fp->filebuf = buf;
	fp->fpos = 555;
	fp->inbuf = 0;
	return(0);
}

#line 0 setnbuf

int setnbuf(fp)
register FILE *fp;
{
	Ptr  p;
	
	if (fp ->window) return(0);
	
	if (! fp->user_buf)
		return(0);
		
	p = NewPtr(BUFSIZ+10);
	fp->user_buf = false;
	fp->filebuf  = p;
	fp->fpos = 555;
	fp->inbuf = 0;
	
	return(0);
}