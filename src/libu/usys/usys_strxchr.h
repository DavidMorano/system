/* usys_strxchr HEADER */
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

  	Name:
	usys_strochr

	Description:
	This subroutine searches for a character in a given
	nul-terminated c-string going forward from the beginning.

*******************************************************************************/

#ifndef	USYSSTRXCHR_INCLUDE
#define	USYSSTRXCHR_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


#ifndef	DECLARATION_STRXCHR
#define	DECLARATION_STRXCHR

EXTERNC_beg
    extern char *strochr(cchar *,int) noex ;
EXTERNC_end

#endif /* DECLARATION_STRXCHR */


#endif /* USYSSTRXCHR_INCLUDE */


