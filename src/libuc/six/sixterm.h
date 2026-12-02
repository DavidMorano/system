/* sixterm HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* find a character or white-space */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	SIXTERM_INCLUDE
#define	SIXTERM_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int	sioterm(cchar *,int,cchar *) noex ;
    extern int	sirterm(cchar *,int,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int siterm(cchar *sp,int sl,cchar *ss) noex {
    	return sioterm(sp,sl,ss) ;
    } /* end */
EXTERNC_end


#endif /* SIXTERM_INCLUDE */


