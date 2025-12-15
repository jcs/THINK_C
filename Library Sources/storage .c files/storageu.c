/************************************************************************/
/*																		*/
/*	Copyright (C) 1986 THINK Technologies, Inc.	All rights reserved.    */
/*																		*/
/************************************************************************/

/*
	Storage function library.  All of the UNIX storage allocation and
	disposition routines provided with the LightspeedC compiler are contained
	in this module.  The header "storageu.h" contains definitions for the routines
	contained herein.


UNIX compatibility storage procedures for level 1 and level 2 memory mgmt.

allmem(nkbytes)
bldmem(nkbytes)
getmem(nbytes)
getml(nbytes)
lsbrk(nbytes)
rbrk()
rlsmem(cp,nbytes)
rlsml(cp,nbytes)
rstmem()
sbrk(nbytes)
sizmem()
*/

#include "Storageu.h"

#ifndef _MemoryMgr_
#include "MemoryMgr.h"
#endif

#define NULL 	0L
#define ERROR	-1

/********************************************************/
/*														*/
/*		UNIX level 1 & level 2 storage allocation		*/
/*														*/
/********************************************************/	

/* need some variables to manage memory pools */

static	unsigned long	poolsize=0;	/* Size of pool in bytes */
static	Handle	poolhandle=NULL;	/* Handle to memory pool */
static	char 	*bldbrk=NULL;		/* beginning of level 2 memory pool */
static	char	*getbrk=NULL;		/* end of actively allocated level 2 */
static	char	*endbrk=NULL;		/* end address of pool */
static	char	allmemflag=0;		/* allmem has been called flag */

#define	L2POOLSIZE	30*1024	/* size of automatic level 2 memory pool */

/* forward references */

char *getbytes();
void initfreepool();


#line 0 allmem
int	allmem()
{
int status;

	if (allmemflag) return (ERROR);

	status = bldmem(0);
	
	allmemflag = 1;
	
	return (status);
}

#line 0 bldmem
int bldmem(n)
int n;
{
unsigned long m = n;

	if (allmemflag) return (ERROR);

	/* set up the level 2 memory pool to be n K bytes if n!=0 */
	
	if ((getbrk = bldbrk = lsbrk(m=(m?(m<<10):L2POOLSIZE)))==NULL)
		return (ERROR);
	
	/* remember end position so we know when allocation area runs out */
	
	endbrk = bldbrk + m;
	return (0);
}


#line 0 getmem
char *getmem(nbytes)
unsigned int nbytes;
{
	return (getml((long)nbytes));
}


#line 0 getml
char *getml(lnbytes)
unsigned long lnbytes;
{
	if (getbrk) return (getbytes(lnbytes));
	return (lsbrk(lnbytes));
}

#line 0 lsbrk
char *lsbrk(lnbytes)
register unsigned long lnbytes;
{
register char *p;

	/* odd sizes are illegal for lsbrk and are rounded upwards */
	
	if (lnbytes & 1) lnbytes++;
	
	if (poolhandle)
	{
		/* pool aready exists, create pointer to current end */
		
		p = *poolhandle + poolsize;
		
		/* grow it in place since we aren't allowed to move it */
		
		SetHandleSize(poolhandle, poolsize+lnbytes);
		
		if (MemErr) return (NULL);
		
		poolsize += lnbytes;
		
		return (p);
	}
	
	/* Create new pool */
	
	if (poolhandle = NewHandle(lnbytes))
	{
		poolsize = lnbytes;
		HLock(poolhandle);
		return (*poolhandle);
	}
	
	return (NULL);

}

#line 0 rlsmem
int	rlsmem(cp,nbytes)
char *cp;
unsigned int nbytes;
{
	return (rlsml(cp, (long)nbytes));
}

#line 0 rlsml
int	rlsml(cp,lnbytes)
register char *cp;
unsigned long lnbytes;
{
	/* Make sure pointer is within the pool */
	
	if (cp < *poolhandle) return (ERROR);
	
	/* memory allocated from primary pool before calling allmem()
		or bldmem() cannot be reclaimed if released */
	
	if (getbrk == NULL)
		return (0);

	if ((cp+lnbytes) > getbrk) return (ERROR);
	
	/* OK, it's in the pool, now put it onto the free list,
		note that if cp is odd, block is marked as unusable (third param) */
	
	return (putfreepool(cp, lnbytes, !((int)cp&1)));
}

#line 0 rstmem
void rstmem()
{
	/* reinitialize level 2 memory pool */
	
	initfreepool();
	
	/* reset allocation point */
	
	getbrk = bldbrk;
	
	/* pretend that allmem() was never called */
	
	allmemflag = 0;
}

#line 0 rbrk
void rbrk()
{
	if (poolhandle)
	{
		/* release all level 2 free pool memory */
		
		rstmem();
		
		/* now release level 1 pool memory */
		
		HUnlock(poolhandle);
		DisposHandle(poolhandle);
		poolhandle = NULL;
		bldbrk = endbrk = getbrk = NULL;
		
		/* our memory pool is now restored to its initial state */
	}
}

#line 0 sbrk
char *sbrk(nbytes)
unsigned int nbytes;
{
char *p;

	if ((p = lsbrk((long)nbytes)) == NULL) return ((char*)ERROR);
	
	return (p);
}


#line 0 sizmem
long sizmem()
{
	/* return unallocated memory pool size, note that this does
		not include any memory given back to the free pool */
		
	return (endbrk - getbrk);
}



/********************************************************/
/*														*/
/*				Internal support procedures, etc.		*/
/*														*/
/********************************************************/	

typedef struct {
char *offset;
unsigned long size;
int usable;
} freeliststruct;

#define FREELISTUNIT (10*sizeof(freeliststruct))

#define	delentry(freep, freecount, index)\
	BlockMove(freep+1, freep, (--freecount-index)*sizeof(*freep))
	
#define	addentry(freep, freecount, index)\
	BlockMove(freep, freep+1, (freecount++-index)*sizeof(*freep))


static	freeliststruct	**freehandle=NULL;
static	int		freecount=0;
static unsigned long freemax=0;
char *getfreepool();


#line 0 getbytes
static char *getbytes(lnbytes)
register unsigned long lnbytes;
{
register unsigned long size;
register char *p;

	/* if there isn't a memory pool created, it's an error */
	
	if (poolhandle == NULL) return (NULL);
	
	/* See if we can get something from already deallocated memory */
	
	if (p=getfreepool(lnbytes)) return (p);
	
	if ( getbrk+lnbytes > endbrk)
	{
		/* Not enough free pool memory, try to get more, rounded to 1K */
		
		size = (lnbytes+1023) & ~1023;
		
		/* This may fail if lots of memory has been allocated */
		
		if (lsbrk(size) == NULL) return (NULL);
		
		endbrk += size;
	}
	
	/* Allocate from the pool */
	
	p = getbrk;
	
	/* can't allow allocation of space on odd byte addresses, so
		 round to the next byte */
		
	if (lnbytes & 1)
	{
		if (putfreepool(p + lnbytes, 1L, false)) return (NULL);
		lnbytes++;
	}
	
	getbrk += lnbytes;
	return (p);
}

#line 0 initfreepool
static void initfreepool()
{
	if (freehandle) DisposHandle(freehandle);
	
	freehandle = NULL;
	freecount = 0;
	freemax = 0;
}

#line 0 putfreepool	
static int putfreepool(cp, lnbytes, usable)
register char *cp;
register unsigned long lnbytes;
int usable;
{
register freeliststruct *freep;
register int i, done=false;

	if (freehandle == NULL)
	{
		/* Create a free list */
		
		if ((freehandle = (freeliststruct**)
			NewHandle(freemax = FREELISTUNIT)) == NULL)
		 return (ERROR);
	
		freecount = 0;
	}

	HLock(freehandle);

	/* Determine insertion point in free list */

	for (i=0, freep = *freehandle; (i<freecount)&&(freep->offset<cp); 
			freep++, i++);
	
	if (i>0)
	{
		/* check if this item overlaps previous entry */

		if (((freep-1)->offset + (freep-1)->size) > cp)
		{
			/* yes, it's an error */
			
			HUnlock(freehandle);
			return (ERROR);
		}

		/* see if we can combine the item with the previous entry */

		if (((freep-1)->offset + (freep-1)->size) == cp)
		{
			/* yes, combine it */
			(freep-1)->size += lnbytes;
			done = true;
		}
	}
	
	if (!done && (i<freecount))
	{
		/* check if this item overlaps the next entry */

		if ((cp+lnbytes) > freep->offset)
		{
			/* yes, error */
			
			HUnlock(freehandle);
			return (ERROR);
		}

		/* see if we can combine the item with the next entry */

		if ((cp+lnbytes) == freep->offset)
		{
			/* yes, combine it */
			freep->size += lnbytes;
			freep->offset = cp;
			freep->usable = (!((int)cp&1));
			done = true;
		}
	}
	
	if (done)
	{
		/* now see if we have to combine the two entries */
		
		if ((i>0) && (i<freecount))
		{
			/* both entries exist, so try to combine them */
			
			if (((freep-1)->offset + (freep-1)->size) == freep->offset)
			{
				/* yes, combine them both into the previous entry */
				
				(freep-1)->size += freep->size;
				
				/* now delete the second entry */
				
				delentry(freep, freecount, i);
			}
		}
	}
	else
	{
		if (freecount==freemax)
		{
			/* Need to grow the free list, first make freep relative */
		
			freep -= (unsigned long) *freehandle;
			
			/* Allow free list to roam about */
			
			HUnlock(freehandle);
			
			/* resize it */
			
			SetHandleSize(freehandle, freemax+=FREELISTUNIT);
		
			if (MemErr) return (ERROR);
			
			HLock(freehandle);
			
			/* now make freep absolute again */
			
			freep += (unsigned long) *freehandle;
		}
		
		/* Need to slide down entries to make room for new one */

		addentry(freep, freecount, i);

		freep->offset = cp;
		freep->size = lnbytes;
		
		freep->usable = usable;
	}
	
	HUnlock(freehandle);

	if (freecount == 0) initfreepool();

	return (0);
}

#line 0 getfreepool
static char *getfreepool(lnbytes)
register unsigned long lnbytes;
{
register freeliststruct *freep;
register char *oddptr, *cp = NULL;
register int i;


	/* There may not be a free list */
	if (freehandle == NULL) return (NULL);
	
	/* guess we have to scan through... */
	HLock(freehandle);
	
	for (i=0, freep=*freehandle; ((i<freecount)&&(freep->size<lnbytes))
									&&(!freep->usable);
			freep++, i++);
	
	if (i == freecount)
	{
		/* got to end of list without finding sufficient space */
		
		HUnlock(freehandle);
		return (NULL);
	}
	
	/* decrease free pool allocated amount by lnbytes (or so) */
	
	cp = freep->offset;
	
	/* can't allow allocation of space on odd byte addresses, so
		 round to the next byte */
		
	if ((lnbytes & 1) && (freep->size != lnbytes))
	{
		oddptr = cp + lnbytes;
		lnbytes++;
	}
		
	freep->offset += lnbytes;
	
	if ((freep->size -= lnbytes) == 0)
		delentry(freep, freecount, i);
	
	HUnlock(freehandle);
	
	/* if we allocated an odd number of bytes, put the odd byte on the
		free list, but make it unavailable for allocation */
		
	if (oddptr)
		if (putfreepool(oddptr, 1L, false)) return ((char*)ERROR);

	return (cp);
}

