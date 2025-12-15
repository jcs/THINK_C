/*	(C) Copyright 1986. THINK Technologies, Inc.  All rights reserved. */	

#ifndef	_unixh_
#include "unix.h"
#endif

#ifndef	_QuickDraw_	
#include "QuickDraw.h"
#endif

extern	GrafPort stdioPort;

#line 0 eraseplot

void eraseplot()
{
	Init_stdio();
	putch('\f');
}

#line 0 line

void line(x1,y1,x2,y2)
int x1,y1,x2,y2;
{
	Init_stdio();
	MoveTo(x1,y1);
	LineTo(x2,y2);
}

#line 0 move

void move(x,y)
int x,y;
{
	Init_stdio();
	MoveTo(x,y);
}

#line 0 circle

void circle(x,y,r)
int x,y,r;
{
Rect rect;
Pattern p;

	Init_stdio();
	SetRect(&rect,x-r/2,y-r/2,x+r/2,y+r/2);
	PaintArc(&rect,0,360);
}

#line 0 cont

void cont(x,y)
int x,y;
{
	Init_stdio();
	LineTo(x,y);
}

#line 0 point

void point(x,y)
int x,y;
{
Rect rect;
	
	Init_stdio();
	SetRect(&rect,x,y,x+1,y+1);
	PaintRect(&rect);
}

#line 0 label

void label(s)
char *s;
{
	Init_stdio();
	CtoPstr(s);
	DrawString(s);
	PtoCstr(s);
}

