/* removes HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* convert a single character to a given case */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-10, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	REMOVES_INCLUDE
#define	REMOVES_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int	removes(cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int rmdirs(cchar *dn) noex {
	return removes(dn) ;
    } /* end subroutine */
EXTERNC_end


#endif /* REMOVES_INCLUDE */


