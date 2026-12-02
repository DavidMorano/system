/* siwht HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find a character or white-space */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	SIWHT_INCLUDE
#define	SIWHT_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int	siwht		(cchar *,int) noex ;
    extern int	siwhtchr	(cchar *,int,int) noex ;
    extern int	siwhtbrk	(cchar *,int,cchar *) noex ;
EXTERNC_end


#endif /* SIWHT_INCLUDE */


