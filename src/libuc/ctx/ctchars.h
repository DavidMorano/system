/* ctchars HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* subroutines to convert an integer to a decimal string */
/* version %I% last-modified %G% */


/* revision history:

	= 2023-10-14, David A­D­ Morano
	I wrote this just to have an extra value-digit conversion 
	facility available.

*/

/* Copyright © 2023 David A­D­ Morano.  All rights reserved. */

#ifndef	CTCHARS_INCLUDE
#define	CTCHARS_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<stdintx.h>		/* LIBU */


EXTERNC_beg
    extern int ctcharsi		(char *,int,int,int)		noex ;
    extern int ctcharsl		(char *,int,int,long)		noex ;
    extern int ctcharsll	(char *,int,int,longlong)	noex ;
EXTERNC_end

EXTERNC_beg
    extern int ctcharsui	(char *,int,int,uint)		noex ;
    extern int ctcharsul	(char *,int,int,ulong)		noex ;
    extern int ctcharsull	(char *,int,int,ulonglong)	noex ;
EXTERNC_end

#ifdef	__cplusplus
    inline int ctchars	(char *bp,int bl,int b,int v)		noex {
	return ctcharsi(bp,bl,b,v) ;
    } /* end */
    inline int ctchars	(char *bp,int bl,int b,long v)		noex {
	return ctcharsl(bp,bl,b,v) ;
    } /* end */
    inline int ctchars	(char *bp,int bl,int b,longlong v)	noex {
	return ctcharsll(bp,bl,b,v) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int ctchars	(char *bp,int bl,int b,uint v)		noex {
	return ctcharsui(bp,bl,b,v) ;
    } /* end */
    inline int ctchars	(char *bp,int bl,int b,ulong v)		noex {
	return ctcharsul(bp,bl,b,v) ;
    } /* end */
    inline int ctchars	(char *bp,int bl,int b,ulonglong v)	noex {
	return ctcharsull(bp,bl,b,v) ;
    } /* end */
#endif /* __cplusplus */


#endif /* CTCHARS_INCLUDE */


