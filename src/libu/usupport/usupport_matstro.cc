/* usupport_matstro SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* USUPPORT Match-String-Option */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-12-01, David A­D­ Morano
	Module was originally written.

*/

/* Copyright (c) 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	matstro{x}c

	Description:
	Check that the given string matches at least a MINIMUM
	number of leading characters for some string in the given
	array of strings.  If we get a match, we return the array
	index.  If we do not match, we return "less-than-zero".

	Synopsis:
	int matstro{x}c(cchar *const *a,int n,cchar *sp,int sl) noex

	Arguments:
	{x}		one of: b, i, f
	a		array of string to match against
	n		minimum number of characters that must match
	sp		string to test against array
	sl		length of test string

	Returns:
	>=0		index of match in array
	<0		no match found (not further distinguished)

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD |UCHAR_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usupport_toxc.hh"
#include	"usupport_comstrx.hh"
#include	"usupport_matstrx.hh"	/* <- needed for default case */
#include	"usupport_matstro.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */


/* imported namespaces */

using libu::comstrbc ;			/* subroutine */
using libu::comstric ;			/* subroutine */
using libu::comstrfc ;			/* subroutine */
using libu::tobc ;			/* subroutine */
using libu::touc ;			/* subroutine */
using libu::tofc ;			/* subroutine */


/* local typedefs */

extern "C" {
    typedef int (*toxc_f)	(int) noex ;
    typedef int (*comx_f)	(cchar *,cchar *,int) noex ;
    typedef int (*matx_f)	(con mainv,cchar *,int) noex ;
} /* end extern */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct mater {
	toxc_f		toxc ;
	comx_f		comx ;
	matx_f		matx ;
	mater(toxc_f t,comx_f n,matx_f m) noex { 
	    toxc = t ;
	    comx = n ;
	    matx = m ;
	} ; /* end ctor */
	int matstrox(con mainv,int,cchar *,int) const noex ;
	int tox(int ch) const noex {
	    return toxc(ch & UCHAR_MAX) ;
	} ; /* end */
    } ; /* end struct (mater) */
} /* end namespace */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

namespace libu {
    int matstrobc(con mainv a,int n,cchar *sp,int sl) noex {
	mater	mo(tobc,comstrbc,matstrbc) ;
	return mo.matstrox(a,n,sp,sl) ;
    } /* end subroutine (matstrobc) */
    int matstroic(con mainv a,int n,cchar *sp,int sl) noex {
	mater	mo(tolc,comstric,matstric) ;
	return mo.matstrox(a,n,sp,sl) ;
    } /* end subroutine (matstroic) */
    int matstrofc(con mainv a,int n,cchar *sp,int sl) noex {
	mater	mo(tofc,comstrfc,matstrfc) ;
	return mo.matstrox(a,n,sp,sl) ;
    } /* end subroutine (matstrofc) */
} /* end namespace (libu) */


/* local subroutines */

int mater::matstrox(con mainv a,int n,cchar *sp,int µsl) const noex {
	int		ai = -1 ;
	if (int sl ; a && ((sl = getlenstr(sp,µsl)) > 0)) ylikely {
	    if (n >= 0) {
	        cint lch = tox(sp[0]) ;
	        for (int m, i = 0 ; a[i] ; i += 1) {
	            cchar	*ap = a[i] ;
	            if ((m = (lch == tox(ap[0]))) > 0) {
	                m = comx(ap,sp,sl) ;
	            } /* end */
	            if ((m == sl) && ((m >= n) || (ap[m] == eos))) {
		        ai = i ;
		        break ; 
	            } /* end */
	        } /* end for */
	    } else {
	        ai = matx(a,sp,sl) ;
	    } /* end */
	} /* end if (getlenstr) */
	return ai ;
} /* end method (mater::matstrox) */


