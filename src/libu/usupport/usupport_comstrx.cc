/* usupport_comstrx SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* match on the leading part of a string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-10, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	comstr{x}c

	Names:
	comstrbc
	comstric
	comstrfc

	Description:
	Calculate the number of characters that two strings have in
	common from their leading edges.  If we get a match at all
	we return the number of characters matched.  If we do not
	get a match, we return a negative number.  The second given
	string is allowed to have an optional length supplied.

	Synopsis:
	int comstr{x}c(cchar **bs,cchar *sp,int n) noex

	Arguments:
	{x}		one of: b, i, f
	bs		base string to compare against
	sp		test-string to test against the base string
	n		length of test-string

	Returns:
	>=0		length of matched string (0=no-match)
	<0		error (-1 only due to NULL argument)

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD |INT_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usupport_toxc.hh"
#include	"usupport_comstrx.hh"


/* local defines */


/* imported namespaces */

using libu::tobc ;			/* subroutine */
using libu::touc ;			/* subroutine */
using libu::tofc ;			/* subroutine */


/* local typedefs */

extern "C" {
    typedef int (*toxc_f)(int) noex ;
} /* end extern (C) */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local int comstrxc(toxc_f,ccharp,ccharp,int) noex ;


/* local variables */


/* exported variables */


/* exported subroutines */

namespace libu {
    int comstrbc(cchar *bs,cchar *sp,int sl) noex {
	return comstrxc(tobc,bs,sp,sl) ;
    } /* end subroutine (comstrbc) */
    int comstric(cchar *bs,cchar *sp,int sl) noex {
	return comstrxc(touc,bs,sp,sl) ;
    } /* end subroutine (comstric) */
    int comstrfc(cchar *bs,cchar *sp,int sl) noex {
	return comstrxc(tofc,bs,sp,sl) ;
    } /* end subroutine (comstrfc) */
} /* end namespace (libu) */


/* local subroutines */

local int comstrxc(toxc_f tox,cchar *bs,cchar *sp,int n) noex {
	int		i = -1 ; /* return-value */
	if (bs && sp) ylikely {
	    int rc ;
	    int ch1, ch2 ;
	    if (n < 0) n = INT_MAX ;
	    for (i = 0 ; i < n ; i += 1) {
		ch1 = mkchar(bs[i]) ;
		ch2 = mkchar(sp[i]) ;
	        rc = tox(ch1) - tox(ch2) ;
		if (rc || !ch1 || !ch2) break ;
	    } /* end for */
	} /* end if (non-null) */
	return i ;
} /* end subroutine (comstrxc) */


