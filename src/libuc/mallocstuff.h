/* mallocstuff HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscellaneous |malloc(3c)| related */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-06-11, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	MALLOCSTUFF_INCLUDE
#define	MALLOCSTUFF_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern char	*mallocbuf	(void *,int) noex ;
    extern char	*mallocstr	(cchar *) noex ;
    extern char	*mallocstrw	(cchar *,int) noex ;
    extern char	*malloctest	(int) noex ;
EXTERNC_end


#endif /* MALLOCSTUFF_INCLUDE */


