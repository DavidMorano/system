/* usupport_comstrk SUPPORT */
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

	Name:
	comstrk{x}c

	Description:
	Check that the given string matches (case independently)
	the LEADING part of some string in the given array of
	strings.  If we get a match, we return the number of characters
	matched.  If we do not match, we return a negative number.

	Synopsis:
	int comstrk{x}c(cchar *bs,cchar *sp,int n) noex

	Arguments:
	{x}		one of: b, i, f
	bs		base string to compare against
	sp		test-string to test against the base string
	n		length of test-string

	Returns:
	>=0		match found and it matched up to this length
	<0		no match or error

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD |INT_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usupport_toxc.hh"
#include	"usupport_comstrk.hh"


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

local inline int mkch(int ch) noex {
    	ch &= UCHAR_MAX ;
    	if (ch == '=') {
	    ch = eos ;
	} /* end */
    	return ch ;
} /* end subroutine (mkch) */

local int comstrkxc(toxc_f,ccharp,ccharp,int) noex ;


/* local variables */


/* exported variables */


/* external subroutines */

namespace libu {
    int comstrkbc(cchar *bs,cchar *sp,int sl) noex {
	return comstrkxc(tobc,bs,sp,sl) ;
    } /* end subroutine (comstrkbc) */
    int comstrkic(cchar *bs,cchar *sp,int sl) noex {
	return comstrkxc(touc,bs,sp,sl) ;
    } /* end subroutine (comstrkic) */
    int comstrkfc(cchar *bs,cchar *sp,int sl) noex {
	return comstrkxc(tofc,bs,sp,sl) ;
    } /* end subroutine (comstrkfc) */
} /* end namespace (libu) */


/* local subroutines */

local int comstrkxc(toxc_f tox,cchar *bs,cchar *sp,int n) noex {
	int		i = -1 ; /* return-value */
	if (bs && sp) ylikely {
	    int rc ;
	    int ch1, ch2 ;
	    if (n < 0) n = INT_MAX ;
	    for (i = 0 ; i < n ; i += 1) {
		ch1 = mkch(bs[i]) ;
		ch2 = mkch(sp[i]) ;
	        rc = tox(ch1) - tox(ch2) ;
		if (rc || !ch1 || !ch2) break ;
	    } /* end for */
	} /* end if (non-null) */
	return i ;
} /* end subroutine (comstrkxc) */


