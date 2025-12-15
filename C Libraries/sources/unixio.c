
/*
 *  unixio.c
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#include "unix.h"
#include "fcntl.h"
#include "errno.h"
#include "ansi_private.h"

#include <FileMgr.h>

int _fmode = O_BINARY;

static FILE *file(int);


int
open(filename, mode)
char *filename;
int mode;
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
creat(filename, mode)
char *filename;
int mode;
{
	return(open(filename, O_WRONLY|O_CREAT|O_TRUNC));
}


int
fileno(fp)
FILE *fp;
{
	if (fp)
		return(fp - __file);
	return(-1);
}


FILE *
fdopen(fd, mode)
int fd;
char *mode;
{
	return(file(fd));
}


int
read(fd, buf, n)
int fd;
char *buf;
unsigned n;
{
	FILE *fp;

	if (fp = file(fd)) {
		if (n == 0)
			return(0);
		n = fread(buf, 1, n, fp);
		if (n || feof(fp))
			return(n);
	}
	return(-1);
}


int
write(fd, buf, n)
int fd;
char *buf;
unsigned n;
{
	FILE *fp;

	if (fp = file(fd)) {
		if (n == 0)
			return(0);
		n = fwrite(buf, 1, n, fp);
		if (n)
			return(n);
	}
	return(-1);
}


int
close(fd)
int fd;
{
	FILE *fp;
	
	if (fp = file(fd))
		return(fclose(fp));
	return(-1);
}


long
lseek(fd, ofs, whence)
int fd, whence;
long ofs;
{
	FILE *fp;
	
	if (fp = file(fd)) {
		if (fseek(fp, ofs, whence) == 0)
			return(ftell(fp));
	}
	return(-1);
}


long
tell(fd)
int fd;
{
	FILE *fp;
	
	if (fp = file(fd))
		return(ftell(fp));
	return(-1);
}


int
getw(fp)
FILE *fp;
{
	int x;
	
	if (fread(&x, sizeof(int), 1, fp))
		return(x);
	return(EOF);
}


int
putw(x, fp)
int x;
FILE *fp;
{
	if (fwrite(&x, sizeof(int), 1, fp))
		return(x);
	return(EOF);
}


int
unlink(filename)
char *filename;
{
	return(remove(filename));
}


int
isatty(fd)
int fd;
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
file(fd)
int fd;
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
