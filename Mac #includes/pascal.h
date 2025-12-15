
/*
 *  pascal.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#ifndef __pascal__
#define __pascal__

pascal void CallPascal(...) = { 0x205F, 0x4E90 };
pascal char CallPascalB(...) = { 0x205F, 0x4E90 };
pascal int  CallPascalW(...) = { 0x205F, 0x4E90 };
pascal long CallPascalL(...) = { 0x205F, 0x4E90 };

char *CtoPstr(char *);
char *PtoCstr(char *);

#endif __pascal__