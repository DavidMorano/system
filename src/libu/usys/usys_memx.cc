/* usys_memx SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* miscellaneous (XXX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 2001-04-11, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 2001 David A-D- Morano.  All rights reserved. */

/*******************************************************************************

  	Names:
	memochr
	memrchr

  	Description:
	These are a part of a group of subroutines that should have 
	always been available in all POSIX-like systems.

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<climits>		/* CSTD |UCHAR_MAX| + |INT_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |memchr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_memx.h"


void *memochr	(void *sp,int sch,size_t nsz)	noex {
    	void *rp = nullptr ;
	if (sp && (nsz > 0)) {
	    rp = memchr(sp,sch,nsz) ;
	} /* end if (non-null) */
    	return rp ;
} /* end subroutine (memochr) */

void *memrchr	(void *sp,int sch,size_t nsz)	noex {
    	void *rp = nullptr ;
	if (sp && (nsz > 0)) {
	    con ucharp	usp = conv<ucharp>(sp) ;
	    sch &= UCHAR_MAX ;
	    while ((nsz-- > 0) && (rp == nullptr)) {
		if (usp[nsz] == sch) rp = (usp + nsz) ;
	    } /* end for */
	} /* end if (non-null) */
    	return rp ;
} /* end subroutine (memrchr) */


