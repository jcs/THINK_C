
/*
 *  unixio.c
 *
 *  Copyright (c) 1993 Symantec Corporation.  All rights reserved.
 *
 */

#include <MacHeaders>

#include "unix.h"
#include "fcntl.h"
#include "errno.h"
#include "ansi_private.h"
#include "stat.h"

int _fmode = O_BINARY;

static FILE *file(int);

static int
__stat(unsigned char *filename, struct stat *sr)
{
	CInfoPBRec	pb;
	HFileInfo	*hpb = (HFileInfo *)&pb;
	short		rc;
	
	// setup the parameter block and make a synchronous PB call
	hpb->ioCompletion = nil;
	hpb->ioVRefNum = hpb->ioFDirIndex = 0;
	hpb->ioNamePtr = filename;
	hpb->ioDirID = 0L;
	errno = PBGetCatInfoSync(&pb);
	if (errno)
		return -1;
	// fill in the 'stat' structure
	if(hpb->ioFlAttrib & 16)
		sr->st_mode = S_IFDIR;
	else
		sr->st_mode = S_IFREG;
	sr->st_dev = 0;									// who cares?
	sr->st_ito = hpb->ioDirID;						// hard file number
	sr->st_nlink = 0;								// no links
	sr->st_uid = getuid();							// use default uid and
	sr->st_gid = getgid();							// gid
	sr->st_size = hpb->ioFlLgLen;					// logical data fork length
	sr->st_atime = sr->st_mtime = hpb->ioFlMdDat;	// access/mod dates the same
	sr->st_ctime = hpb->ioFlCrDat;					// the creation
	return 0;
}

// should be const char *filename
int
stat(char *filename, struct stat *sr)
{
	char buf[63];
	
	return __stat(__c2p(filename, buf), sr);
}

int
fstat(int fd, struct stat *sr)
{
	FILE *f;
	unsigned char fname[63];
	FCBPBRec pb;
	
	f = file(fd);
	pb.ioCompletion = nil;
	pb.ioFCBIndx = 0;
	pb.ioRefNum = f->refnum;
	pb.ioNamePtr = fname;
	errno = PBGetFCBInfoSync(&pb);
	if (errno)
		return -1;
	return __stat(fname, sr);
}

int
open(char *filename, int mode)
{
	int omode = fsRdPerm, oflag = 0;
	
		/*  set read/write permission  */
		
	if (mode & O_WRONLY)
		omode = fsWrPerm;
	if (mode & O_RDWR)
		omode = fsRdWrPerm;
		
		/*  set open flags  */
		
	if (mode & O_CREAT)
		oflag |= F_CREAT;
	if (mode & O_TRUNC)
		oflag |= F_TRUNC;
	if (mode & O_EXCL)
		oflag |= F_EXCL;
	if (mode & O_APPEND)
		oflag |= F_APPEND;
		
		/*  set text/binary mode  */
	
	if (!(mode & (O_TEXT|O_BINARY)))
		mode = _fmode;
	if (!(mode & O_TEXT))
		oflag |= F_BINARY;
		
		/*  open file  */
		
	return(fileno(__open(filename, omode, oflag, __getfile())));
}


int
creat(char *filename, int mode)
{
	return(open(filename, O_WRONLY|O_CREAT|O_TRUNC));
}


int
fileno(FILE *fp)
{
	if (fp)
		return(fp - __file);
	return(-1);
}


FILE *
fdopen(int fd, char *mode)
{
	return(file(fd));
}


int
read(int fd, char *buf, unsigned n)
{
	FILE *fp;

	if (fp = file(fd)) {
		if (n == 0)
			return(0);
		if (fp->dirty)
			fflush(fp);
		n = fread(buf, 1, n, fp);
		if (n || feof(fp))
			return(n);
	}
	return(-1);
}


int
write(int fd, char *buf, unsigned n)
{
	FILE *fp;

	if (fp = file(fd)) {
		if (n == 0)
			return(0);
		if (!fp->dirty)
			fflush(fp);
		n = fwrite(buf, 1, n, fp);
		if (n)
			return(n);
	}
	return(-1);
}


int
close(int fd)
{
	FILE *fp;
	
	if (fp = file(fd))
		return(fclose(fp));
	return(-1);
}


long
lseek(int fd, long ofs, int whence)
{
	FILE *fp;
	
	if (fp = file(fd)) {
		if (fseek(fp, ofs, whence) == 0)
			return(ftell(fp));
	}
	return(-1);
}


long
tell(int fd)
{
	FILE *fp;
	
	if (fp = file(fd))
		return(ftell(fp));
	return(-1);
}


int
getw(FILE *fp)
{
	int x;
	
	if (fread(&x, sizeof(int), 1, fp))
		return(x);
	return(EOF);
}


int
putw(int x, FILE *fp)
{
	if (fwrite(&x, sizeof(int), 1, fp))
		return(x);
	return(EOF);
}


int
unlink(char *filename)
{
	return(remove(filename));
}


int
isatty(int fd)
{
	register FILE *fp;
	
	if ((unsigned) fd < FOPEN_MAX) {
		fp = &__file[fd];
		if (fp->window || fp->std)
			return(1);
	}
	return(0);
}


/*
 *  file - translate "file descriptor" to "file pointer"
 *
 */

static FILE *
file(int fd)
{
	register FILE *fp;
	
	if ((unsigned) fd < FOPEN_MAX) {
		fp = &__file[fd];
		if (fp->refnum || fp->std)
			return(fp);
	}
	errno = EBADF;
	return(NULL);
}

