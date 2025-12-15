
/*
 *  setjmp.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#define _H_setjmp

typedef long jmp_buf[11];

int setjmp(jmp_buf);
void longjmp(jmp_buf, int);
