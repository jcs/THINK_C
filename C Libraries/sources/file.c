
/*
 *  file.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "stdio.h"
#include "string.h"
#include "errno.h"
#include "ansi_private.h"

#include <FileMgr.h>


static char *gen(char *, char *, int *);


/*
 *  remove - delete file
 *
 */

int
remove(s)
char *s;
{
	ioParam pb;
	char buf[FILENAME_MAX];
	
	pb.ioNamePtr = __c2p(s, buf);
	pb.ioVRefNum = 0;
	pb.ioVersNum = 0;
	asm {
		lea		pb,a0
		_PBDelete
	}
	if (pb.ioResult) {
		errno = pb.ioResult;
		return(-1);
	}
	return(0);
}


/*
 *  rename - rename file
 *
 */

int
rename(s, t)
char *s, *t;
{
	ioParam pb;
	char old[FILENAME_MAX], new[FILENAME_MAX];
	
	pb.ioNamePtr = __c2p(s, old);
	pb.ioVRefNum = 0;
	pb.ioVersNum = 0;
	pb.ioMisc = (Ptr) __c2p(t, new);
	asm {
		lea		pb,a0
		_PBRename
	}
	if (pb.ioResult) {
		errno = pb.ioResult;
		return(-1);
	}
	return(0);
}


/*
 *  tmpfile - create a scratch file
 *
 *  The file will automatically be deleted when it is closed.
 *
 */

FILE *
tmpfile()
{
	static int index;
	char buf[L_tmpnam];
	register FILE *fp;
	
	if (gen(buf, "scratch", &index) && (fp = fopen(buf, "wb+"))) {
		fp->delete = 1;
		return(fp);
	}
	return(NULL);
}


/*
 *  tmpnam - generate unique name
 *
 */

char *
tmpnam(s)
char *s;
{
	static char buf[L_tmpnam];
	static int index;
	
	if (s == NULL)
		s = buf;
	return(gen(s, "temp", &index));
}


/*
 *  gen - generate unique name (common code)
 *
 */

static char *
gen(buf, root, index)
char *buf, *root;
register int *index;
{
	int start = *index;
	fileParam pb;
	
	buf[0] = strlen(root) + 4;
	pb.ioNamePtr = (StringPtr) buf;
	pb.ioVRefNum = 0;
	pb.ioFVersNum = 0;
	pb.ioFDirIndex = 0;
	
		/*  cycle looking for available file name  */
		
	do {
		if (++*index > 9999)
			*index = 1;
		sprintf(&buf[1], "%s%.4d", root, *index);
		asm {
			lea		pb,a0
			_PBGetFInfo
		}
		if (pb.ioResult == fnfErr)
			goto done;
	} while (*index != start);
	return(NULL);

		/*  success - convert to C string  */
		
done:
	asm {
		movea.l	buf,a0
		movea.l	a0,a1
		moveq	#0,d0
		move.b	(a0)+,d0
@1		move.b	(a0)+,(a1)+
		dbra	d0,@1
	}
	return(buf);
}
