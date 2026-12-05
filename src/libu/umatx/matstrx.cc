/* matstrx SUPPORT */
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
	mat{x}str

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
#include	<usysbase.h>		/* LIBU */
#include	<usupport.h>		/* LIBU */
#include	<ucomx.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usupport_toxc.hh"
#include	"matstrx.h"


/* local defines */


/* imported namespaces */

using libu::tobc ;		/* subroutine */
using libu::touc ;		/* subroutine */
using libu::tofc ;		/* subroutine */


/* local typedefs */

extern "C" {
    typedef int (*toxc_f)	(int) noex ;
    typedef int (*comx_f)	(cchar *,cchar *,int) noex ;
} /* end extern */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct mater {
	toxc_f		toxc ;
	comx_f		comx ;
	mater(toxc_f f1,comx_f f2) noex : toxc(f1), comx(f2) { } ;
	int matpos	(con mainv,ccharp,int) const noex ;
	int matneg	(con mainv,ccharp,int) const noex ;
	int operator () (con mainv,ccharp,int) const noex ;
        int tox(int ch) const noex {
            return toxc(ch & UCHAR_MAX) ;
        } ; /* end */
    } ; /* end struct (matstrx) */
} /* end namespace */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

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


/* local subroutines */

int mater::matpos(con mainv a,cchar *sp,int sl) const noex {
         cint		lch = tox(sp[0]) ;
         int		ai = 0 ;
         for (int m ; a[ai] ; ai += 1) {
             if ((m = ((sl > 0) && (lch == tox(a[ai][0])))) > 0) {
                m = comx(a[ai],sp,sl) ;
             } /* end */
             if ((m == sl) && (a[ai][m] == eos)) break ;
         } /* end for */
         return ai ;
} /* end method (matpos) */

int mater::matneg(con mainv a,cchar *sp,int) const noex {
         cint        lch = tox(sp[0]) ;
         int         ai = 0 ;
         for (int m ; a[ai] ; ai += 1) {
             if ((m = (lch == tox(a[ai][0]))) > 0) {
                 m = comx(a[ai],sp,-1) ;
             } /* end */
             if ((a[ai][m] == eos) && (sp[m] == eos)) break ;
         } /* end for */
         return ai ;
} /* end method (matneg) */

int mater::operator () (con mainv a,cchar *sp,int sl) const noex {
	cnullptr	np{} ;
        int		ai = -1 ;
        if (a && sp) ylikely {
            if (sl >= 0) {
                ai = matpos(a,sp,sl) ;
            } else {
                ai = matneg(a,sp,sl) ;
            } /* end if */
            if (a[ai] == np) ai = -1 ;
        } /* end if (non-null) */
	return ai ;
} /* end method (operator) */


