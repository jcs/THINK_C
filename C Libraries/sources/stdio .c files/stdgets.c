/*
	Routines for LightspeedC

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.

		This file contains:

			 fgetc, fgets, gets, ungetc.
*/

#ifndef _stdioh_
#include "stdio.h"
#endif

#ifndef _FileMgr_
#include "FileMgr.h"
#endif

extern Boolean _echo;
extern int		_get_char_from_keyboard();

static	int	maxchars = 0;	/* allow unlimited length gets if zero */

#line 0 fgetc()
int	fgetc(who)
register FILE *who;
{
register unsigned int	c;
register int	err;

	if((!who)||(!who->InUse))	/* error if file not open	*/
	{
		errno = fnOpnErr;
		return(EOF);
	}

	if(!who->rd)	/* check for read permission */
		{
		errno = who->last_error = permErr;
		return(EOF);
	}

	if (who->StdStream)	/* if from keyboard	*/
	{
		if(who->look_full)				/* is look_ahead buffer full	*/
		{							/* if buffer is full...			*/
			who->look_full = false;			/* set to empty				*/
			return((int)who->look_ahead);	/* return then character	*/
		}
		c = _get_char_from_keyboard();

		if ((_echo) && (c != EOF))
			fputc(c, who);
		return(c);
	}

		if (who->fpos >= who->inbuf)
		{
			if (err = read_into_buffer(who))
				if (err != eofErr)
					return(EOF);

				if(!who->inbuf)
				{
					errno = who->last_error = eofErr;
					return(EOF);
				}
		}
		c = (unsigned char)*(who->filebuf + who->fpos++);
		if ((!who->binary)&&(c == '\r'))
			c = '\n';
		return(c);
}

#line 0 fgets()
char *fgets(s,n,who)
register char *s;
register int	 n;
register FILE *who;
{
register int	c;
register char	*scopy = s;

	if (n ==0) return (NULL);
	
	if (who == stdin && who->StdStream)
	{
		maxchars = n;
		return (gets(s));
	}
	
	/* loop until EOF or \n	*/

	while (--n>=0 && (c=fgetc(who))!= EOF)	
		{
		if (c == '\b')
		{
			if (scopy != s)
			{
				n += 2;
				scopy--;
			}
			else
				n++;
		}
		else
			if ((*scopy++ = c) == '\n')		/* placing character into user	*/
				break;							/* defined buffer.				*/
	}

	if (s != scopy)							/* if buffer is modified..		*/
		*scopy = '\0';						/* Insert null in buffer		*/
						
	return((scopy == s) ? NULL : s);	/* Return pointer to buffer	*/
}


#line 0 gets()
char *gets(s)
register char *s;
{
register int	c;
register char	*scopy = s;
register Boolean orig_echo = _echo, checkchars = (maxchars > 0);

	/* checkchars will be true if invoked by fgets for stdin */
	
	/* handle our own echoing */

	if (stdin->StdStream && _echo) Init_stdio();
	
	Set_Echo(false);
	
	/*loop until EOF or \n	*/

	while ((c=fgetc(stdin))!= EOF)
	{
		if (c == '\b')
		{
			if (scopy != s)
			{
				if (stdin->StdStream && orig_echo)
				{
					putch('\b');
					putch(' ');
					putch('\b');
				}

				*--scopy = ' ';
			}
		}
		else
		{
			if (stdin->StdStream && orig_echo)
				putch(c);
				
			if ((*scopy++ = c) == '\n')
			{
				if (!checkchars) scopy--;
				break;
			}
					
			if (checkchars)
				if (--maxchars == 0) break;
		}

	}

	if ((scopy != s) || (c == '\n'))
	{
		*scopy = '\0';
	}
	else
		s = NULL;

	Set_Echo(orig_echo);
	
	maxchars = 0;	/* gets always resets to zero */

	return(s);
}


#line 0 ungetc()
int	ungetc(c,who)
	register int c;
	register FILE *who;

{
	if ((!who)||(!who->InUse))	/* If file not open		*/
		{
		errno = fnOpnErr;
		return(EOF);
	}

	if ((int)c==EOF)			/* ignore EOF characters*/
		return(EOF);


	if((who->StdStream)&&(who->rd))
		{
		if (who->look_full)		/* if buffer is full	*/
			return(EOF);		/* return EOF			*/

		who->look_full = true;	/* set buffer to full	*/
		who->look_ahead = c;	/* put char in buffer	*/
		return((int)c);			/* return character		*/
	}

	if ((who->fpos>BUFSIZ)||(who->fpos==0))
		return(EOF);


	who->fpos -= 1;
	*(who->filebuf+who->fpos) = c;

	return(c);					/* return the character	*/
}

