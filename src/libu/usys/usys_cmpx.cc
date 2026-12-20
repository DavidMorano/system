/* usys_cmpx SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* miscellaneous (SNX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-06-16, David A­D­ Morano
	This subroutine was written to get some commonality across
	our most used operating systems. 

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Names:
	cmpstr
	cmpstrn
	cmpstrw
	cmpmem

	Description:
	These are string-copy operations.

	Notes:
	1. The subroutine |cmpstrw(3usys)|, or something very similar
	to it, should be provided by the C-language standard library.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |strcmp(3c)| + |strncmp(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_lenstr.hh"
#include	"usys_cmpx.h"


/* local defines */


/* local namespaces */

using usys::lenstr ;			/* subroutine */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

int cmpstr(ccharp s1,ccharp s2) noex {
	return strcmp(s1,s2) ;
} /* end subroutine (cmpstr) */

int cmpstrn(ccharp s1,ccharp s2,int n) noex {
	return strncmp(s1,s2,size_t(n)) ;
} /* end subroutine (cmpstrn) */

int cmpstrw(ccharp s1,ccharp sp,int sl) noex {
    	int	rc = 0 ;
	if (s1 && sp) ylikely {
	    int i = 0 ; /* used-afterwards */
	    cucharp us1 = ucharp(s1) ;
	    cucharp usp = ucharp(sp) ;
	    if (sl < 0) sl = lenstr(sp) ;
	    while (i < sl) {
		rc = (us1[i] - usp[i]) ;
		if (rc || !us1[i] || !usp[i]) break ;
		i += 1 ;
	    } /* end while */
	    if ((rc == 0) && (i == sl)) {
		rc = us1[i] ;
	    } /* end */
	} /* end if (non-null) */
	return rc ;
} /* end subroutine (cmpstrw) */

int cmpmem(cvoidp s1,cvoidp s2,int n) noex {
	return memcmp(s1,s2,size_t(n)) ;
} /* end subroutine (cmpmem) */


