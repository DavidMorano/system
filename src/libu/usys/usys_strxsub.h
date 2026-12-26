/* usys_strxsub HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* c-string comparisons */
/* version %I% last-modified %G% */


/* revision history:

	= 1999-06-08, David A­D­ Morano
	This code was originally written for some reason.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	USYSSTRXSUB_INCLUDE
#define	USYSSTRXSUB_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


#ifndef	DECLARATION_STRXSUB
#define	DECLARATION_STRXSUB

EXTERNC_beg
    extern char	*strosub(cchar *,cchar *) noex ;
    extern char	*strrsub(cchar *,cchar *) noex ;
EXTERNC_end

#endif /* DECLARATION_STRXSUB */


#endif /* USYSSTRXSUB_INCLUDE */


