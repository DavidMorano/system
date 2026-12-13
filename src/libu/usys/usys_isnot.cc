/* usys_isnot SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* part of the general operating system support subroutines */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

/* revision history:

	= 1998-04-11, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A-D- Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	usys_isnot

	Description:
	These subroutines are part of the general operating system
	support package.

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<sys/types.h>		/* system types */
#include	<unistd.h>		/* POSIX® |getpid(2)| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* |getenv(3c)| + |getprogname(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usysrets.h>		/* LIBU «- the money shot! */
#include	<localmisc.h>		/* LIBU */

#include	"usys_isnot.hh"


constexpr int		rsnotpres[] = {
	SR_NOENT,
    	SR_ACCESS,
	SR_PERM,
	SR_STALE,
	0
} ; /* end array (rsnot) */

constexpr int		rsnotproc[] = {
	SR_SRCH,
    	SR_NOSYS,
	0
} ; /* end array (rsnot) */

local bool isoneof(cintp,int) noex ;

namespace usys {
    bool isnotpresent(int rs) noex {
	return isoneof(rsnotpres,rs) ;
    } /* end subroutine (isnotpresent) */
    bool isnotprocess(int rs) noex {
	return isoneof(rsnotproc,rs) ;
    } /* end subroutine (isnotprocess) */
} /* end namespace (usys) */


/* local subroutines */

local bool isoneof(cintp rsa,int rs) noex {
    	bool	f = false ;
	for (int v, i = 0 ; ((v = rsa[i])) ; i += 1) {
	    if ((f = (rs == v))) break ;
	} /* end for */
	return f ;
} /* end subroutine (isoneof) */


