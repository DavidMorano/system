/* usys_strxsub SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find a character in a counted string */
/* version %I% last-modified %G% */


/* revision history:

	= 1999-06-08, David A­D­ Morano
	This code was originally written for some reason.

*/

/* Copyright © 1999 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	strosub
	strrsub

	Description:
	These subroutines search for a substring within a given c-string,
	either searching forward or backwards.

	Synopsis:
	char *strosub(cchar *s,cchar *ss) noex
	char *strrsub(cchar *s,cchar *ss) noex

	Arguments:
	s		c-string to test
	ss		sub-string to test for

	Returns:
	-		pointer to the beginning of the found substring
	nullptr		the substring was not found

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD |UCHAR_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |strstr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_cmpx.h"
#include	"usys_strxsub.h"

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

char *strosub(cchar *sp,cchar *ss) noex {
    	char		*rsp = nullptr ;
	if (sp && ss) ylikely {
	    rsp = strstr(sp,ss) ;
	} /* end if (non-null) */
    	return rsp ;
} /* end subroutine (strosub) */

char *strrsub(cchar *sp,cchar *ss) noex {
	char		*rsp = nullptr ;
	bool		f = false ;
	if (int sl ; ss && (sl = getlenstr(sp)) >= 0) ylikely {
	    if (cint n = lenstr(ss) ; (n > 0) && (sl >= n)) ylikely {
                cint chx_ss = (ss[0] & UCHAR_MAX) ;
		for (rsp = charp((sp + sl) - n) ; rsp >= sp ; rsp -= 1) {
		    if ((*rsp & UCHAR_MAX) == chx_ss) {
	                f = (cmpstrn(rsp,ss,n) == 0) ;
	                if (f) break ;
		    } /* end if (character match) */
	        } /* end for */
	    } /* end if (lenstr) */
	} /* end if (getlenstr) */
	return (f) ? rsp : nullptr ;
} /* end subroutine (strrsub) */


