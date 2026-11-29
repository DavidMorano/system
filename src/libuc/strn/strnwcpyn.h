/* strnwcpyn HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* perform variable counted c-string operations */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRNWCPYN_INCLUDE
#define	STRNWCPYN_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */

#include	<strnwcpyx.h>


EXTERNC_beg
    local inline char *strnncpy(char *dp,cchar *sp,int sl,int sz) noex {
    	return strnwcpy(dp,sz,sp,sl) ;
    } /* end */
EXTERNC_end


#endif /* STRNWCPYN_INCLUDE */


