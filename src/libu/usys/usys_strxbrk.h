/* usys_strxbrk HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscellaneous (XXX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Library:
	usys_strxbrk

	Description:
	This file contains the UNIX® system types that the brain-damaged
	MacOS operating system does NOT have.  We are trying in a
	very small way to make up for some of the immense brain-damage
	within the Apple Darwin operating system.

*******************************************************************************/

#ifndef	USYSSTRXBRK_INCLUDE
#define	USYSSTRXBRK_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


#ifndef	DECLARATION_STRXBRK
#define	DECLARATION_STRXBRK

EXTERNC_beg
    extern char	*strobrk(cchar *,cchar *) noex ;
    extern char	*strrbrk(cchar *,cchar *) noex ;
EXTERNC_end

#endif /* DECLARATION_STRXBRK */


#endif /* USYSSTRXBRK_INCLUDE */


