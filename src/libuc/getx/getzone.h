/* getzone HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* get the HZ ("hertz") value from the operating system */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-10, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	GETZONE_INCLUDE
#define	GETZONE_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int	getzonename(char *,int) noex ;
    extern int	getzoneabbr(char *,int) noex ;
EXTERNC_end


#endif /* GETZONE_INCLUDE */


