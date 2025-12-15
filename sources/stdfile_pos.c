/*
	Routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.
*/

#ifndef _stdioh_
#include "stdio.h"
#endif

#ifndef _FileMgr_
#include "FileMgr.h"
#endif

/*
 * This file contains fseek, ftell, fflush, rewind.
 */

#line 0 fseek()
int	fseek(who,offset,type)
register FILE *who;
register long offset;
int  type;
{
ioParam	pb;			/* my parameter block for PB's	*/
register long	eofile;		/* save EOF */
register long	posfile;	/* save current position in file */
register int	err, mactype;
	
	if (who->StdStream)
		return(errno = EOF);

	if (who->mod)
		if (write_to_buffer(who))
			return(EOF);

	/* always get EOF */

	pb.ioRefNum = who->refnum;

	if (err = who->last_error = PBGetEOF(&pb,false))
	{
		errno = err;
		return(EOF);
	}

	eofile = (long) pb.ioMisc;

	switch(type)
	{
		case 0:	/* offset from beginning of file */
			break;

		case 1:	/* offset from current file position */
			if ((posfile = ftell(who)) == -1L)
				return (EOF);

			offset += posfile;
			break;

		case 2:	/* offset from logical end of file */
			offset += eofile;
			break;

		default:	/* parameter error */
			errno = who->last_error = paramErr;
			return(EOF);
	}
	
	who->look_full = false;		/* set look_ahead buffer to empty */
	who->fpos  = BUFSIZ+10;		/* force look to disk for block */
	who->inbuf = 0;

	/* attempt to extend file requires write access */

	if (offset > eofile)
	{
		if (! who->wr)
		{
			who->last_error = errno = wrPermErr;
			return(EOF);
		}
		
		/* just do a seteof to extend -- characters between the existing
			eof and the new file position are garbage characters */

		pb.ioMisc = (char *) offset;
		if (err = who->last_error = PBSetEOF(&pb, false))
			errno = err;

		return(err);
	}

	pb.ioPosMode = fsFromStart;
	pb.ioPosOffset = offset;
	if (err = who->last_error = PBSetFPos(&pb,false))
		errno = err;

	return(err);
}


#line 0 ftell()
long	ftell(who)
register FILE *who;
{
	ioParam	pb;			/* my parameter block for PB's	*/
	register int 	err;
	
	if (who->StdStream)
		return(errno = EOF);

	pb.ioRefNum = who->refnum;

	if(who->last_error = (err = (PBGetFPos(&pb,false))))
		{
		errno = err;
		return(-1L);
	}

	return((who->fpos>BUFSIZ)?pb.ioPosOffset:pb.ioPosOffset+who->fpos);
}


#line 0 fflush()
int	fflush(who)
register FILE *who;
{
	ioParam	pb;			/* my parameter block for PB's	*/
	int vrefnum;
	register int	err;
	
	pb.ioRefNum = who->refnum;

	if (who->mod)
		if (write_to_buffer(who))
			return(EOF);


	if (err=(GetVRefNum(who->refnum,&vrefnum)))	/* get VRefNum*/
		{
		errno = err;
		return(EOF);
	}
	pb.ioVRefNum = vrefnum;
	pb.ioNamePtr = 0L;
	if (err = (PBFlshVol(&pb,false)))			/* flush vol  */
		{
		errno = err;
		return(EOF);
	}
	return(0);
}


#line 0 rewind()
void	rewind(who)
FILE *who;
{
	ioParam	pb;			/* my parameter block for PB's	*/

	fseek(who,0L,0);
}
