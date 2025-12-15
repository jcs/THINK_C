
/*
 *  fcntl.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#define _H_fcntl

#define O_WRONLY		0x0001
#define O_RDWR			0x0002
#define O_CREAT			0x0004
#define O_TRUNC			0x0008
#define O_EXCL			0x0010
#define O_APPEND		0x0020
#define O_TEXT			0x0040
#define O_BINARY		0x0080

extern int _fmode;

#define O_RDONLY		0
#define O_NDELAY		0
#define O_SYNC			0
#define O_NOCTTY		0
#define O_NONBLOCK		0
