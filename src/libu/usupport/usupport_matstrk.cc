/* usupport_matstrk SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* match the key part of a string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-12-01, David A­D­ Morano
	Module was originally written.

*/

/* Copyright (c) 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	matstrk

	Description:
	Check that the key of the given string matches EXACTLY some
	key-string in the given array of strings.  If we get a
	match, we return the array index.  If we do not match, we
	return something "less-than-zero."  Currently, zero-length
	keys are not allowed.

	Synopsis:
	int matstrk(con mainv a,cchar *sp,int sl) noex

	Arguments:
	a		array of strings to match against
	sp		string to test against array
	sl		length of test string

	Returns:
	>=0		index of match in array
	<0		no match found (not further distinguished)

	Notes:
	1. This version does not use the |comstrkw(3usys)| subroutine
	because that subroutine is not currently in the LIBU USYS
	partition.
	2.  Currently zero-lngth keys are not allowed.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usupport_cmpstrk.hh"
#include	"usupport_comstrk.hh"
#include	"usupport_matstrk.hh"


/* local defines */


/* imported namespaces */

using libu::cmpstrk ;			/* subroutine */
using libu::comstrk ;			/* subroutine */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local variables */


/* forward references */

constexpr bool isend(cint ch) noex {
	return ((ch == eos) || (ch == '=')) ;
} /* end subroutine */


/* local variables */


/* exported variables */


/* exported subroutines */

namespace libu {
    int matstrk(con mainv a,cchar *sp,int sl) noex {
    	int		ai = 0 ; /* return-value */
	bool 		f = false ;
	if (a && sp) ylikely {
	    if (sl > 0) {
	        cint sch = sp[0] ; /* ok: everything promotes the same */
	        for (int m ; a[ai] ; ai += 1) {
		    if ((m = (sch == a[ai][0])) > 0) {
		        m = comstrk(a[ai],sp,sl) ;
		    } /* end */
		    f = (((m == sl) || isend(sp[m])) && isend(a[ai][m])) ;
		    if (f) break ;
	        } /* end for */
	    } else if (sl < 0) {
	        cint sch = sp[0] ; /* ok: everything promotes the same */
	        for ( ; a[ai] ; ai += 1) {
	            if (sch == a[ai][0]) {
		        f = (cmpstrk(a[ai],sp) == 0) ;
		    } else {
		        f = (isend(sp[0]) && isend(a[ai][0])) ;
		    } /* end */
		    if (f) break ;
	        } /* end for */
	    } /* end if */
	} /* end if (non-null) */
	return (f) ? ai : -1 ;
    } /* end subroutine (matstrk) */
} /* end namespace (libu) */


