/* ucgethostx SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* interface components for UNIX® library-3c */
/* get the "hostname" (really the "nodename") of the current machine */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-06-16, David A­D­ Morano
	This code was originally written.

	= 2026-11-28, David A­D­ Morano
	I changed the |uc_gethostname(3uc)| subroutine to just call
	the companion version in the LIBU library (|u_gethostname(3ui)|).
	I did this to guarantee consistent behavior with the buffer
	length and the overflow sematics.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	uc_gethostid
	uc_gethostname

	Description:
	These subroutines get "host" information.  The
	|uc_gethostname(3uc)| subroutine gets the 'hostname' of the
	current machine.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<unistd.h>		/* POSIX® */
#include	<cerrno>		/* CSTD */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU |u_gethost{x](3u)| */
#include	<localmisc.h>		/* LIBU */

#include	"ucgetx.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */


/* local namespaces */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

int uc_gethostid(ulong *lp) noex {
	return u_gethostid(lp) ;
} /* end subroutine (uc_gethostid) */

int uc_gethostname(char *hbuf,int hlen) noex {
	return u_gethostname(hbuf,hlen) ;
} /* end subroutine (uc_gethostname) */


