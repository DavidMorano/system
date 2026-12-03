/* strxcmp HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* c-string comparisons */
/* version %I% last-modified %G% */


/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRXCMP_INCLUDE
#define	STRXCMP_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<strings.h>		/* BSD |str{x}cmp(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<strnxcmp.h>		/* LIBUC |strnndictcmp(3uc)| */

#include	<stremacmp.h>
#include	<strkeycmp.h>
#include	<strvalcmp.h>
#include	<strxxxxcmp.h>
#include	<strleadcmp.h>
#include	<strpcmp.h>
#include	<dictdiff.h>


EXTERNC_beg
    local inline int strdictcmp(cchar *s1,cchar *s2) noex {
	return strnndictcmp(s1,-1,s2,-1) ;
    } /* end subroutine */
EXTERNC_end


#endif /* STRXCMP_INCLUDE */


