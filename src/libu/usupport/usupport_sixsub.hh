/* usupport_sixsub HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find a substring in a c-string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-23, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	USUPPORTSIXSUB_INCLUDE
#define	USUPPORTSIXSUB_INCLUDE
#ifdef	__cplusplus


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


namespace libu {
    extern int siosubbc(ccharp,int,ccharp) noex ;
    extern int sirsubbc(ccharp,int,ccharp) noex ;
    extern int siosubic(ccharp,int,ccharp) noex ;
    extern int sirsubic(ccharp,int,ccharp) noex ;
    extern int siosubfc(ccharp,int,ccharp) noex ;
    extern int sirsubfc(ccharp,int,ccharp) noex ;
} /* end namespace (libu) */


#endif /* __cplusplus */
#endif /* USUPPORTSIXSUB_INCLUDE */


