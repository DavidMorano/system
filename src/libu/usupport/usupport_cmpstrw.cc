/* usupport_cmpstrw SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* compare a (NUL-terminated) base c-string with a counted c-string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	Originally written for a convenience.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	cmpstrw{x}

	Description: 
	This subroutine compares two strings, but the second string
	is allowed to be counted instead of NUL terminated.

	Synopsis:
	int cmpstrw{x}(cchar *s1,cchar *s2,int s2len) noex

	Arguments:
	{×}	one of: b, i, f
	s1	one string
	s2	second string
	s2len	length of second string

	Returns:
	>0	first string is greater than the second
	0	both strings are equal (as compared)
	<0	first string is less than the second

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
#include	"usupport_cmpstrn.hh"
#include	"usupport_comstrx.hh"
#include	"usupport_cmpstrw.hh"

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


/* external subroutines */


/* external variables */


/* local structures */

namespace {
   struct cmper {
	int x(cc *,cc *,int)			const noex ;
	virtual int tox(int ch) 		const noex = 0 ;
	virtual int comx(cc *,cc *,int)		const noex = 0 ;
   } ; /* end struct (cmper) */
   struct cmperbc : cmper {
	int tox(int ch)				const noex override final {
	    return (ch & UCHAR_MAX) ;
	} ; /* end */
	int comx(cc *s1,cc *s2,int sl)		const noex override final {
	    return comstrbc(s1,s2,sl) ;
	} ; /* end */
   } ; /* end struct */
   struct cmperic : cmper {
	int tox(int ch)				const noex override final {
	    return touc(ch & UCHAR_MAX) ;
	} ; /* end */
	int comx(cc *s1,cc *s2,int sl)		const noex override final {
	    return comstric(s1,s2,sl) ;
	} ; /* end */
   } ; /* end struct */
   struct cmperfc : cmper {
	int tox(int ch)				const noex override final {
	    return tofc(ch & UCHAR_MAX) ;
	} ; /* end */
	int comx(cc *s1,cc *s2,int sl)		const noex override final {
	    return comstrfc(s1,s2,sl) ;
	} ; /* end */
   } ; /* end struct */
} /* end namespace */


/* forward references */


/* local variables */


/* external subroutines */


/* exported subroutines */

namespace libu {
    int cmpstrwbc(cchar *s1,cchar *s2,int s2len) noex {
	cmperbc co ;
	return co.x(s1,s2,s2len) ;
    } /* end subroutine (cmpstrwbc) */
    int cmpstrwic(cchar *s1,cchar *s2,int s2len) noex {
	cmperic co ;
	return co.x(s1,s2,s2len) ;
    } /* end subroutine (cmpstrwic) */
    int cmpstrwfc(cchar *s1,cchar *s2,int s2len) noex {
	cmperfc co ;
	return co.x(s1,s2,s2len) ;
    } /* end subroutine (cmpstrfc) */
} /* end namespace (libu) */


/* local subroutines */

int cmper::x(cchar *s1,cchar *s2,int µs2len) const noex {
	int		rc = 0 ;
	if (s1 && s2) ylikely {
	    rc = tox(*s1) ;
	    if (cint s2len = getlenstr(s2,µs2len) ; s2len > 0) ylikely {
	        if ((rc = (tox(*s1) - tox(*s2))) == 0) {
	             if (cint m = comx(s1,s2,s2len) ; m < s2len) {
		        rc = tox(s1[m]) - tox(s2[m]) ;
		    } else {
		        rc = tox(s1[m]) ;
		    } /* end */
	        } /* end if (first characters were equal) */
	    } /* end if (getlenstr) */
	} /* end if (non-null) */
	return rc ;
} /* end method (cmper::x) */


