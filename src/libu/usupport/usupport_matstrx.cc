/* usupport_matstrx SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* UNIX® kernel support subroutines */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-26, David A­D­ Morano
	This was first written to give a little bit to UNIX® what
	we have in our own circuit-pack OSes!

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	matstr{x}c

	Description:
	Check that the given string matches EXACTLY some string in
	the given array of strings.  This is not a prefix match.
	If we get a match, we return the array index.  If we do not
	match, we return "less-than-zero".

	Synopsis:
	int matstr{x}c(mainv a,cchar *sp,int sl) noex

	Arguments:
	{x}		one of: b, i, f
	a		array of string to match against
	sp		string to test against array
	sl		length of test string

	Returns:
	>=0		index of match in array
	<0		no match found (not further distinguished)

	Notes:
	1. Rationale for using templates rather than passing a 
	function-pointer:
	The thinking is that I want the template instantiation to
	"see" any inlined subroutine and optimize it all out rather
	than being forced to actually call a subroutine (if only a
	pointer was supplied).  Anyway, that was the thinking, even
	if misguided.  Also note that this goes against one of the
	major coding standard rules which is: to optimize for space
	rather than time (without the compiler doing that operation
	itself).

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD |UCHAR_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usupport_toxc.hh"
#include	"usupport_comstrx.hh"
#include	"usupport_matstrx.hh"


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
    typedef int (*toxc_f)(int) noex ;
    typedef int (*comx_f)(cchar *,cchar *,int) noex ;
} /* end extern */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct mater {
	toxc_f		toxc ;
	comx_f		comx ;
	mater(toxc_f f1,comx_f f2) noex : toxc(f1), comx(f2) { } ;
	int operator () (con mainv,ccharp,int) const noex ;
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
    int matstrbc(con mainv a,cchar *sp,int sl) noex {
	mater mo(tobc,comstrbc) ;
	return mo(a,sp,sl) ;
    } /* end subroutine (matstrbc) */
    int matstric(con mainv a,cchar *sp,int sl) noex {
	mater mo(touc,comstric) ;
	return mo(a,sp,sl) ;
    } /* end subroutine (matstric) */
    int matstrfc(con mainv a,cchar *sp,int sl) noex {
	mater mo(tofc,comstrfc) ;
	return mo(a,sp,sl) ;
    } /* end subroutine (matstrfc) */
} /* end namespace (libu) */


/* local subroutines */

int mater::operator () (con mainv a,cchar *sp,int sl) const noex {
        int		ai = 0 ; /* return-value */
	bool		f = false ;
        if (a && sp) ylikely {
            if (int m ; sl > 0) {
                cint lch = tox(sp[0]) ;
                for ( ; a[ai] ; ai += 1) {
                    if ((m = ((sl > 0) && (lch == tox(a[ai][0])))) > 0) {
                        m = comx(a[ai],sp,sl) ;
                    }
                    f = ((m == sl) && (a[ai][m] == eos)) ;
		    if (f) break ;
                } /* end for */
            } else if (sl < 0) {
                cint lch = tox(sp[0]) ;
                for ( ; a[ai] ; ai += 1) {
                    if ((m = (lch == tox(a[ai][0]))) > 0) {
                        m = comx(a[ai],sp,-1) ;
                    }
                    f = ((a[ai][m] == eos) && (sp[m] == eos)) ;
		    if (f) break ;
                } /* end for */
            } /* end if */
        } /* end if (non-null) */
        return (f) ? ai : -1 ;
} /* end method (operator) */


