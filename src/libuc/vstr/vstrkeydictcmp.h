/* vstrkeydictcmp HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* v-string key-comparison functions */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	VSTRKEYDICTCMP_INCLUDE
#define	VSTRKEYDICTCMP_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern int	vstrkeydictcmpo(cchar **,cchar **) noex ;
    extern int	vstrkeydictcmpr(cchar **,cchar **) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int vstrkeydictcmp(cchar **s1pp,cchar **s2pp) noex {
    	return vstrkeydictcmpo(s1pp,s2pp) ;
    } /* end */
EXTERNC_end


#endif /* VSTRKEYDICTCMP_INCLUDE */


