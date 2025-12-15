/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#define	_ioh_
#define	O_RDONLY	0x0000
#define	O_WRONLY	0x0001
#define	O_RDWR		0x0002
#define	O_APPEND	0x0008
#define O_NDELAY	0x0000 /* ignored when ORed with one of the above */

#define	O_CREAT		0x0100
#define	O_TRUNC		0x0200
#define	O_EXCL		0x0400

#define	O_TEXT		0x4000
#define	O_BINARY	0x8000

/*   Default for these functions are int so they don't need to be declared 
int		fileno();
int		open();
int		close();
int		read();
int		write();
int		rename();
int		remove();
int		unlink();
int		creat();
*/