/* cthexstr HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* subroutine to convert a value (as a counted string) to a HEX string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	CTHEXSTR_INCLUDE
#define	CTHEXSTR_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<stdintx.h>		/* LIBU */


EXTERNC_beg
    extern int	cthexstr(char *,int,int,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int cthexstring(char *dp,int dl,cchar *sp,int sl) noex {
	cint	f = true ;
	return cthexstr(dp,dl,f,sp,sl) ;
    } /* end subroutine */
EXTERNC_end


#endif /* CTHEXSTR_INCLUDE */


