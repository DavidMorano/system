/* strwset HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* string-copy variant */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRWSET_INCLUDE
#define	STRWSET_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern char	*strwset(char *dp,int ch,int n) noex ;
EXTERNC_end

EXTERNC_beg
    local inline char *strwblanks(char *dp,int n) noex {
        return strwset(dp,' ',n) ;
    } /* end */
EXTERNC_end


#endif /* STRWSET_INCLUDE */


