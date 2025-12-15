/*
	printf routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.
*/

#ifndef _stdioh_
#include "stdio.h"
#endif

#ifndef _ctypeh_
#include "ctype.h"
#endif

#ifndef	_MacTypes_
#include "MacTypes.h"
#endif

#ifndef	_WindowMgr_
#include "WindowMgr.h"
#endif

#ifndef	_QuickDraw_
#include "QuickDraw.h"
#endif

#ifndef	_EventMgr_
#include "EventMgr.h"
#endif

#ifndef	_FontMgr_
#include "FontMgr.h"
#endif

extern void (*_echo_to_printer_)();	/* global Echo call variable for printer */

GrafPort stdioPort;
static int		 _tab_width = 4;	/* size between tab stops */
static FontInfo _sf;				/* holds the info about the font */
static int	_ch,_cw,_mh,_mw,_sz;	/* various info for putch */
static int	_font,_size,_face,_mode;/* stuff for Stdio_Config */
static	RgnHandle emptyrgn;			/* used for scrolling */

static Boolean _default = true;		/* true for default font */
Boolean _inited = false;			/* whether Mac is inited yet */
static Boolean _screen = false;		/* whether screen is inited */
static Boolean _click_on = true;	/* wait at exit from program */
Boolean _echo = true;				/* Echo status for keyboard input */

static int row = 1;
static int col = 1;


#line 0 Click_On()
void	Click_On(flag)
{
	_click_on = flag;
}

#line 0 click_to_continue()
static void	click_to_continue()
{
	/* if (emptyrgn) DisposeRgn(emptyrgn); - gets blasted on exit anyway */
	
	if (_click_on)
	{
		gotoxy(_mw/2-12,_mh);
		cputs("click mouse to continue.");
		
		while (!Button());
		
		/* pdg- 6/10/86 - then wait for release of button */
		
		while (Button());
	}
}

#line 0 Init_stdio()
void Init_stdio()
{
	if (_inited && _screen) return;

	if (!_inited)
	{
		_inited = true;
		InitGraf(&thePort);
		InitFonts();
		InitWindows();
		InitDialogs(0L);
		TEInit();
	}

	if (!_screen)
	{
		_screen = true;
		OpenPort(&stdioPort);
		HideCursor();
		EraseRect(&stdioPort.portRect);

		if (_default)
		{
			_font = monaco;
			_size = 9;
			_face = 0;
			_mode = srcOr;
		}
		TextFont(_font);
		TextSize(_size);
		_sz = _size; /* should be the same as above */
		TextFace(_face);
		TextMode(_mode);
		GetFontInfo(&_sf);
		_ch = _sf.ascent+_sf.descent+_sf.leading;
		_cw = _sf.widMax;
		_mw = (stdioPort.portRect.right)/_cw - 1; /* 13-Feb-86 */
		_mh = (stdioPort.portRect.bottom - 11)/_ch - 1;
		
		/* set up exit procedure */
		
		onexit(click_to_continue);
	}
}

#line 0 Stdio_Config()
void Stdio_Config(font,size,face,mode)
int	font,size,face,mode;
{
	_font = font;
	_size = size;
	_face = face;
	_mode = mode;
	_default = false;
}


#line 0 Set_Echo()
void	Set_Echo(state)
Boolean	state;
{
	_echo = state;
}

/* pdg - 6/10/86 - Stdio_MacInit() allows coexistence of Mac windows and
					stdio if called with flag set to true so stdio won't
					reinitialize all of the Mac stuff. */

#line 0 Stdio_MacInit()
void Stdio_MacInit(flag)
Boolean flag;
{
	_inited = flag;
}

#line 0 cursor_plot
static	void	cursor_plot(erase_block)
Boolean erase_block;
{
register int v;
Rect rect;
PenState ps;

static Boolean Cursor_Inited = false;
	thePort->pnLoc.v = v = row * _ch - _sf.descent;
	
	thePort->pnLoc.h = rect.left = col * _cw;

	GetPenState(&ps);

	PenMode(patXor);
	
	rect.top = v - _sf.ascent;
	rect.right = rect.left + _cw;
	rect.bottom = v + _sf.descent;
	
	if (Cursor_Inited == false)
		Cursor_Inited = true;
	else
		if (erase_block) EraseRect(&rect);
			else PaintRect(&rect);
			
	SetPenState(&ps);
}


#line 0 Set_Tab
void	Set_Tab(len)
int	len;
{
	_tab_width = 1;

	if (len < 1) _tab_width = len;
}

#line 0 gotoxy
void	gotoxy(x,y)
int	x,y;
{
	Init_stdio();
	
	if ((x<=_mw)&&(y<=_mh))
	{
		cursor_plot(false);
		col = x+1;
		row = y+1;
		cursor_plot(false);
	}
}

#line 0 getxpos
int getxpos()
{
	return (col-1);
}

#line 0 getypos
int getypos()
{
	return (row-1);
}

#line 0 putch
void putch(c)
register char c;
{

	Init_stdio();	/* initalize */
	
	if (_echo_to_printer_) (*_echo_to_printer_)(c);

	/* wait here if mouse is down */
	
	while (Button());
	
	if (c<' ')
	{	
		switch(c)
		{
	
			case '\n' :	cursor_plot(false);
						break;
	
			case '\t' : cursor_plot(false);
						while (((col-1) % _tab_width) || (col-1 == 0))
						{
							cursor_plot(true);
							col++;
						}
						break;
	
			case '\r' :	cursor_plot(false);
						col = 1;
						cursor_plot(false);
						return;
	
			case '\b' : cursor_plot(false);
						if (col > 1) col--;
						cursor_plot(true);
						cursor_plot(false);
						return;
	
			case '\f' :	EraseRect(&stdioPort.portRect);
						col = 1;
						row = 1;
						cursor_plot(false);
						return;
	
			case 7	  : SysBeep(5);
						return;
		}
	}
	if (c != '\t')
	{
		if (c != '\n')
		{	/* position and print char */
		
			cursor_plot(true);
		
			DrawChar(c);
		}
		
		if ((++col > _mw) || (c=='\n'))	  /* need to do a newline? */
		{
  			if (row > _mh)
  			{
  				if (!emptyrgn) emptyrgn=NewRgn();
	
				ScrollRect(&stdioPort.portRect,0,-_ch,emptyrgn);
			}
			else
				row++;
				
			col = 1;
		}
	}
	cursor_plot(false);
}

/* the following are for compatibility with windowed version: printf-2-w.c */

#line 0 StdEvent
Boolean StdEvent(event)
{
	return (false);
}

#line 0 stdwsave
stdwsave()
{
	return (0);
}
#line 0 stdwrestore
stdwrestore()
{
	return (0);
}

#line 0 setwindow
setwindow()
{
	return (0);
}

#line 0 fclosew
fclosew()
{
	return (0);
}

/* the following two are not implemented since there is nothing sensible
	that they could return in a non-windowed version of printf */

#ifdef	_NOT_SENSIBLE_
	
#line 0 Get_ScreenPtr
char *Get_ScreenPtr()
{
	return (0);
}

#line 0 Get_WindowPtr
WindowPtr Get_WindowPtr()
{
	return (0);
}

#endif _NOT_SENSIBLE_