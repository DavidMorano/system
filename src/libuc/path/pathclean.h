/* pathclean HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* add a c-string to the end of an existing path c-string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	PATHCLEAN_INCLUDE
#define	PATHCLEAN_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int pathclean(char *,cchar *,int) noex ;
EXTERNC_end


#ifdef	__cplusplus
    extern int pathnclean(char *,int,cchar *,int = -1) noex ;
    inline int pathclean(char *dbuf,cchar *sp) noex {
    	return pathclean(dbuf,sp,-1) ;
    } /* end */
#endif /* __cplusplus */


#endif /* PATHCLEAN_INCLUDE */


