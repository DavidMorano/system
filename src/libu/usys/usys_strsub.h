/* usys_strsub HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscellaneous (STRSUB) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	strsub
	strsubn

  	Description:
	These are a part of a group of subroutines that should have 
	always been available in all POSIX-like systems.

*******************************************************************************/

#ifndef	USYSSTRSUB_INCLUDE
#define	USYSSTRSUB_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern char *strosub	(ccharp,ccharp)		noex ;
    extern char *strrsub	(ccharp,ccharp)		noex ;
EXTERNC_end

EXTERNC_beg
    extern char *strsub		(ccharp,ccharp)		noex ;
EXTERNC_end


#endif /* USYSSTRSUB_INCLUDE */


