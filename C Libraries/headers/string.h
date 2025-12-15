
/*
 *  string.h
 *
 *  Copyright (c) 1989 Symantec Corporation.  All rights reserved.
 *
 */

#define _H_string

#ifndef NULL
#define NULL		((void *) 0)
#endif

#ifndef __size_t
#define __size_t
typedef unsigned long size_t;
#endif

void *memcpy(void *, void *, size_t);
void *memmove(void *, void *, size_t);
char *strcpy(char *, char *);
char *strncpy(char *, char *, size_t);

char *strcat(char *, char *);
char *strncat(char *, char *, size_t);

int memcmp(void *, void *, size_t);
int strcmp(char *, char *);
int strcoll(char *, char *);
int strncmp(char *, char *, size_t);
size_t strxfrm(char *, char *, size_t);

void *memchr(void *, int, size_t);
char *strchr(char *, int);
size_t strcspn(char *, char *);
char *strpbrk(char *, char *);
char *strrchr(char *, int);
size_t strspn(char *, char *);
char *strstr(char *, char *);
char *strtok(char *, char *);

void *memset(void *, int, size_t);
char *strerror(int);
size_t strlen(char *);
