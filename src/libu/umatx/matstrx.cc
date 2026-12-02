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

	Name:
	matstr

	Description:
	Match a given counted c-string to an entry in an array
	of c-strings.

	Synopsis:
    	int matstr(mainv a,cchar *sp,int sl) noex

	Arguments:
	a		array of c-strings
	sp		given counted c-string pointer
	sl		given counted c-string length

	Returns:
	>=0		there was a match and this is the matched array index
	<0		no match

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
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
    struct matstrx {
	toxc_f		toxc ;
	comx_f		comx ;
	matstrx(toxc_f f1,comx_f f2) noex : toxc(f1), comx(f2) { } ;
	int matpos(con mainv a,cchar *sp,int sl) noex {
	    cint	lch = toxc(sp[0]) ;
	    int		i, m ;
	    for (i = 0 ; a[i] ; i += 1) {
	        if ((m = ((sl > 0) && (lch == toxc(a[i][0])))) > 0) {
	           m = comx(a[i],sp,sl) ;
	        } /* end */
	        if ((m == sl) && (a[i][m] == eos)) break ;
	    } /* end for */
	    return i ;
	} /* end method (matpos) */
	int matneg(con mainv a,cchar *sp,int) noex {
	    cint	lch = toxc(sp[0]) ;
	    int		i, m ;
	    for (i = 0 ; a[i] ; i += 1) {
	        if ((m = (lch == toxc(a[i][0]))) > 0) {
	            m = comx(a[i],sp,-1) ;
	        } /* end */
	        if ((a[i][m] == eos) && (sp[m] == eos)) break ;
	    } /* end for */
	    return i ;
	} /* end method (matneg) */
	int operator () (con mainv a,cchar *sp,int sl) noex {
    	    int		rc = -1 ;
	    if (a && sp) {
	        int	i{} ; /* used-afterwards */
	        if (sl >= 0) {
		    i = matpos(a,sp,sl) ;
	        } else {
		    i = matneg(a,sp,sl) ;
	        } /* end if */
	        rc = (a[i]) ? i : -1 ;
	    } /* end if (non-null) */
	    return rc ;
        } /* end method (operator) */
    } ; /* end struct (matstrx) */
} /* end namespace */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

int matstrbc(con mainv a,cchar *sp,int sl) noex {
	matstrx mo(tobc,comstrbc) ;
	return mo(a,sp,sl) ;
} /* end subroutine (matstrbc) */
int matstric(con mainv a,cchar *sp,int sl) noex {
	matstrx mo(touc,comstric) ;
	return mo(a,sp,sl) ;
} /* end subroutine (matstric) */
int matstrfc(con mainv a,cchar *sp,int sl) noex {
	matstrx mo(tofc,comstrfc) ;
	return mo(a,sp,sl) ;
} /* end subroutine (matstrfc) */


