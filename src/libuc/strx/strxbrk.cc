/* strxbrk SUPPORT */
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
	strobrk
	strrbrk

	Description:
	These subroutines are, of course, similar the standard
	|strpbrk(3c)| except that:
       		+ the source string is counted
		+ the search for a character can occur in both obverse and
		reverse order
	Also, the given legnth can be less than one (in which case
	the length is internally computed).

	Synopsis:
	char *strobrk(cchar *s,cchar *ss) noex
	char *strobrk(cchar *s,cchar *ss) noex

	Arguments:
	s		c-string to test
	ss		sub-string to test for

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |strchr(3c)| + |strrchr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usys.h>		/* ILBU |strbrk(3u)| */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"strxbrk.h"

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

char *strobrk(cchar *s,cchar *ss) noex {
    	char		*rsp = nullptr ;
	if (s && ss) ylikely {
	    rsp = strbrk(s,ss) ;
	} /* end if (non-null) */
    	return rsp ;
} /* end subroutine (strobrk) */

char *strrbrk(cchar *s,cchar *ss) noex {
    	cnullptr	np{} ;
	char		*rsp = nullptr ;
	bool		f = false ;
	if (s && ss) ylikely {
	    cint n = lenstr(s) ;
	    rsp = charp(s + n) ;
	    while (--rsp >= s) {
	        cint ch = mkchar(*rsp) ;
	        f = (strchr(ss,ch) != np) ;
	        if (f) break ;
	    } /* end while */
	} /* end if (non-null) */
	return (f) ? rsp : nullptr ;
} /* end subroutine (strrbrk) */


