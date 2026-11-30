/* hasnot HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* does a counted c-string some characteristic? */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright (c) 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	HASNOT_INCLUDE
#define	HASNOT_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern bool hasnotdots(cchar *,int) noex ;
    extern bool hasnotempty(cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    local inline bool hasNotDots(cchar *sp,int sl) noex {
	return hasnotdots(sp,sl) ;
    } /* end */
    local inline bool hasNotEmpty(cchar *sp,int sl) noex {
	return hasnotempty(sp,sl) ;
    } /* end */
EXTERNC_end

EXTERNC_beg
    local inline bool hascontent(cchar *fp,int fl) noex {
	return hasnotempty(fp,fl) ;
    } /* end */
EXTERNC_end


#endif /* HASNOT_INCLUDE */


