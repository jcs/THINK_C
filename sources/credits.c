#include "MacTypes.h"
#include "WindowMgr.h"
#include "FontMgr.h"

#define size 20
#define yoffset 10
#define xoffset 10
#define toupper(c) ((c>='a'&&c<='z')?(c-'a'+'A'):c)

void Initalize(void);
void Put_Up_Boxes(void);
void Put_Up_Box(int x, int y);
void Put_Up_Characters(char c);
void Put_Up_Character(int x, int y, char c);
main(void);

char phrase[] = "Libraries by:@\
@ Robert Alpert\
@  Steve Adams\
@   Paul Garmon\
@\
@Tested By:@\
@ Clement Wang\
@  Rick Tompkins\
@\
@Special Thanks to:@\
@ Steve Stein\
@  Fleet Hill";

int line,row;

main()
{
	int i,j, k;
	int line,row = 1;
	
	Initalize();
	
	for (i='a'; i<='z'; i++)
	{
		Put_Up_Characters(toupper(i));
		
		for (k=40000; k; k--);
	}
	Put_Up_Characters(':');
	
	MoveTo(165, 335);
	TextFont(systemFont);
	TextSize(12);
	DrawString("\pClick the mouse to exit");
	while (!Button());
	while (Button());
}


void Initalize()
{
static GrafPort port;

	InitGraf(&thePort);
	InitFonts();
	InitWindows();
	InitDialogs(0L);
	TEInit();

	OpenPort(&port);
	
	TextFont(monaco);
	TextSize(9);
	TextFace(0);
	TextMode(srcOr);

	HideCursor();
	EraseRect(&port.portRect);

	Put_Up_Boxes();
	
}


void	Put_Up_Boxes()
{	
	int i;
	
	line = row = 1;
	for (i=0; phrase[i] != '\0'; i++)
		{
		switch(phrase[i])
			{
			case ' ':	row++;
						break;
						
			case '@':	row = 1;
						line++;
						break;
						
			case '-':	Put_Up_Box(row,line);
						Put_Up_Character(row++,line,'-');
						break;
			
			default:	Put_Up_Box(row++,line);
						break;
		}
	}
}

void Put_Up_Box(x,y)
int x,y;
{
	Rect rect;
	
	SetRect(&rect, x*size+x+xoffset,y*size+yoffset+1-size,x*size+x+xoffset+size,y*size+yoffset);
	FrameRect(&rect);
}


void Put_Up_Characters(c)
char c;
{	
	int i;
	
	row = line = 1;
	for (i=0; phrase[i] != '\0'; i++)
		{
		switch(phrase[i])
			{
			
			case '@':	row = 1;
						line++;
						break;
			
			case ' ':
			case '-':	row++;
						break;
									
			default:	if (c == toupper(phrase[i]))
							Put_Up_Character(row++,line,c);
						else
							row++;
						break;
		}
	}
}

void Put_Up_Character(x,y,c)
int x,y;
char c;
{
	MoveTo(x*size+x+xoffset+(size*2)/5, y*size+yoffset-(size*2)/5+2);
	DrawChar(c);
}


