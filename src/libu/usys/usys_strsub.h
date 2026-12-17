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
	This file contains the UNIX® system types that the brain-damaged
	MacOS operating system does NOT have.  We are trying in a very
	small way to make up for some of the immense brain-damage within
	the Apple Darwin operating system.

*******************************************************************************/

#ifndef	USYSSTRSUB_INCLUDE
#define	USYSSTRSUB_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern char *strsub		(ccharp,ccharp)		noex ;
    extern char *strsubn	(ccharp,ccharp,int)	noex ;
EXTERNC_end


#endif /* USYSSTRSUB_INCLUDE */


