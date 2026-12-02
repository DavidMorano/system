/* strnxsub HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* find a character in a counted c-string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-23, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRNXSUB_INCLUDE
#define	STRNXSUB_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern char *strnbasesub(cchar *,int,cchar *) noex ;
    extern char *strncasesub(cchar *,int,cchar *) noex ;
    extern char *strnfoldsub(cchar *,int,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    local inline char *strnsub(cchar *sp,int sl,cchar *ss) noex {
    	return strnbasesub(sp,sl,ss) ;
    } /* end */
EXTERNC_end


#endif /* STRNXSUB_INCLUDE */


