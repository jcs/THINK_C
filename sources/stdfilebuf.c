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


#line 0 Get_file_pos()
long Get_file_pos(who)
register FILE *who;
{
	ioParam	pb;			/* my parameter block for PB's	*/

	pb.ioRefNum = who->refnum;

	if(who->last_error = (PBGetFPos(&pb,false)))
		{
		errno = who->last_error;
		return(EOF);
	}
	return(pb.ioPosOffset);
}


#line 0 Set_File_pos()
int Set_File_pos(who,offset)
register FILE *who;
long offset;
{
	ioParam	pb;			/* my parameter block for PB's	*/
	register int		err;

	pb.ioRefNum = who->refnum;
	pb.ioPosMode = fsFromStart;
	pb.ioPosOffset = offset;

	if (err = who->last_error = PBSetFPos(&pb,false));
		errno = err;
	return(err);
}


#line 0 read_into_buffer()
int read_into_buffer(who)
register FILE *who;
{
	register long x;
	ioParam	pb;			/* my parameter block for PB's	*/
	register int err;

	pb.ioRefNum = who->refnum;	/* get refnum */
	pb.ioBuffer = who->filebuf; /* data buffer*/

	x = Get_file_pos(who)+who->inbuf;
	if (err = Set_File_pos(who,x))
		{
		who->inbuf = 0;
		who->fpos = BUFSIZ+10;
		who->mod = false;
		if (who->last_error = err)
			errno = err;
		return(err);
	}
	pb.ioReqCount = BUFSIZ;		/* 512 bytes	  */
	pb.ioPosMode = fsAtMark;	/* start from current file mark */

	if (err = (PBRead(&pb,false)))
		if(err != eofErr)
			{
			errno = who->last_error = err;
			return(err);
		}
	if (err = Set_File_pos(who,x))
		{
		who->last_error = errno = err;
		return(err);
	}
	who->inbuf = pb.ioActCount;
	who->fpos = 0;
	who->mod = false;

	return(0);
}



#line 0 write_to_buffer()
int write_to_buffer(who)
register FILE *who;

{
	register long x;
	ioParam	pb;			/* my parameter block for PB's	*/
	register int err;

	pb.ioRefNum = who->refnum;		/* get refnum */
	pb.ioBuffer = who->filebuf;	/* data buffer*/
	pb.ioPosMode = fsAtMark;		/* start from current file mark */

	if (who->mod)
		{
		pb.ioReqCount = who->fpos;	/* # bytes	  */

		if (err = who->last_error = PBWrite(&pb,false))
			{
			errno = err;
			return(errno);
		}
	}
	who->mod = false;

	if (who->rd)
		{
		x = Get_file_pos(who);

		pb.ioReqCount = BUFSIZE;		/* 512 bytes	  */
		pb.ioPosMode = fsAtMark;		/* start from current file mark */

		if (err = (PBRead(&pb,false)))
			if(err != eofErr)
				goto err6_exit;

		if (err = Set_File_pos(who,x))
			if (err != eofErr)
				{
err6_exit:		who->last_error = errno = err;
				return(err);
			}
		who->inbuf = pb.ioActCount;
	}
	else
		who->inbuf = 0;

	who->fpos = 0;
	return(0);
}

