/* usys_isnot HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

	= 2017-08-01, David A­D­ Morano
	Updated for lack of interfaces in MacOS Darwin

*/

/* Copyright © 1998,2017 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	usys_isnot

	Description:
	Just part of the overall operating system support subroutines.

*******************************************************************************/

#ifndef	USYSISNOT_INCLUDE
#define	USYSISNOT_INCLUDE
#ifdef	__cplusplus


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


namespace usys {
    extern bool	isnotpresent(int) noex ;
    extern bool	isnotprocess(int) noex ;
} /* end namespace (usys) */


#endif /* __cplusplus */
#endif /* USYSISNOT_INCLUDE */


