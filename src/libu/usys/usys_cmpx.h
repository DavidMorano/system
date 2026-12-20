/* usys_cmpx HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscellaneous (CMP) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Names:
	cmpmem
	cmpstr
	cmpstrn
	cmpstrw

  	Description:
	These are string-copy operations.

*******************************************************************************/

#ifndef	USYSCMPX_INCLUDE
#define	USYSCMPX_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern int cmpstr	(ccharp,ccharp)		noex ;
    extern int cmpstrn	(ccharp,ccharp,int)	noex ;
    extern int cmpstrw	(ccharp,ccharp,int)	noex ;
EXTERNC_end

EXTERNC_beg
    extern int cmpmem	(cvoidp,cvoidp,int)	noex ;
EXTERNC_end


#endif /* USYSCMPX_INCLUDE */


