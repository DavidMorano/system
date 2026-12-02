/* cmpstrkw SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* c-string comparisons w/ maximum length and case variations */
/* string key comparison */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-09-10, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	cmpstrkw

	Description:
	This subroutine makes a comparison of the key of a string
	that looks like a SHELL variable assignment.  For example,
	consider the following compound string:
		A=the_dog_house
	The 'A' would be the key, and the part 'the_dog_house' is
	the value.

	Synopsis:
	int cmpstrkw{x}c(cchar *e1p,cchar *e2p,int n) noex

	Arguments:
	e1p		first string
	e2p		second string
	n		maximum number of characters to compare

	Returns:
	>0		the second key is greater than the first
	0		the keys of the strings are equal
	<0		the first key is less than the second

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<algorithm>		/* C++STD |min(3c++)| + |max(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */
#include	<cmporders.h>		/* LIBU */

#include	"usupport_toxc.hh"
#include	"usupport_cmpstrkw.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */


/* imported namespaces */

using std::min ;			/* subroutine */
using std::max ;			/* subroutine */
using libu::tobc ;			/* subroutine */
using libu::touc ;			/* subroutine */
using libu::tofc ;			/* subroutine */


/* local typedefs */

typedef cmporders	co ;

extern "C" {
    typedef int (*toxc_f)	(int) noex ;
    typedef int (*cmpx_f)	(cchar *,cchar *,int) noex ;
} /* end extern (C) */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local inline int getn(cchar *s1,cchar *s2,int n) noex {
	if (n < 0) {
	    cint n1 = lenstr(s1) ;
	    cint n2 = lenstr(s2) ;
	    n = min(n1,n2) ;
	} /* end if */
	return n ;
} /* end subroutine (getn) */

local inline bool isend(int ch) noex {
    	return (ch == '=') || (ch == eos) ;
} /* end subroutine */

local int cmpstrkwx(toxc_f tox,cchar *e1p,cchar *e2p,int n) noex {
	int		rc = 0 ;
	if (e1p && e2p) ylikely {
	    if ((n = getn(e1p,e2p,n)) > 0) {
		int ch1, ch2 ;
	        for (int i = 0 ; (i < n) && *e1p && *e2p ; i += 1) {
		    ch1 = mkchar(*e1p) ;
                    ch2 = mkchar(*e2p) ;
                    if ((ch1 == '=') || (ch2 == '=')) break ;
                    if (tox(ch1) != tox(ch2)) break ;
                    e1p += 1 ;
                    e2p += 1 ;
                } /* end while */
                if (*e1p != *e2p) {
                    ch1 = mkchar(*e1p) ;
                    ch2 = mkchar(*e2p) ;
                    if (isend(ch1)) {
                        rc = isend(ch2) ? 0 : (- ch2) ;
                    } else if (isend(ch2)) {
                        rc = (+ ch1) ;
                    } else {
                        rc = tox(ch1) - tox(ch2) ;
                    } /* end if */
                } /* end if (resolution) */
	    } /* end block */
	} /* end if (non-null) */
	return rc ;
} /* end subroutine (cmpstrkwx) */

local int cmpstrnø(cmpx_f fun,cchar *s1,cchar *s2,int n,co fo) noex {
    	int		rc = 0 ;
	if (s1 || s2) ylikely {
	    rc = +1 ;
	    if (s1) {
		rc = -1 ;
		if (s2) {
		    if (fo) {
		        rc = (- fun(s1,s2,n)) ;
		    } else {
		        rc = (+ fun(s1,s2,n)) ;
		    } /* end if (compare-order) */
		}
	    }
	} /* end if */
	return rc ;
} /* end subroutine (cmpstrnø) */


/* local variables */


/* exported variables */


/* exported subroutines */

namespace libu {
    int cmpstrkwbc(cchar *e1p,cchar *e2p,int n) noex {
	return cmpstrkwx(tobc,e1p,e2p,n) ;
    } /* end subroutine */
    int cmpstrkwic(cchar *e1p,cchar *e2p,int n) noex {
	return cmpstrkwx(touc,e1p,e2p,n) ;
    } /* end subroutine */
    int cmpstrkwfc(cchar *e1p,cchar *e2p,int n) noex {
	return cmpstrkwx(tofc,e1p,e2p,n) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkwbco(cchar *s1,cchar *s2,int n) noex {
	return (+ cmpstrkwbc(s1,s2,n)) ;
    } /* end subroutine */
    int cmpstrkwbcr(cchar *s1,cchar *s2,int n) noex {
	return (- cmpstrkwbc(s1,s2,n)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkwico(cchar *s1,cchar *s2,int n) noex {
    	return (+ cmpstrkwic(s1,s2,n)) ;
    } /* end subroutine */
    int cmpstrkwicr(cchar *s1,cchar *s2,int n) noex {
    	return (- cmpstrkwic(s1,s2,n)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkwfco(cchar *s1,cchar *s2,int n) noex {
    	return (+ cmpstrkwfc(s1,s2,n)) ;
    } /* end subroutine */
    int cmpstrkwfcr(cchar *s1,cchar *s2,int n) noex {
    	return (- cmpstrkwfc(s1,s2,n)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkwøbco(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnø(cmpstrkwbc,s1,s2,n,cmporder_obverse) ;
    } /* end subroutine */
    int cmpstrkwøbcr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnø(cmpstrkwbc,s1,s2,n,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkwøico(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnø(cmpstrkwic,s1,s2,n,cmporder_obverse) ;
    } /* end subroutine */
    int cmpstrkwøicr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnø(cmpstrkwic,s1,s2,n,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkwøfco(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnø(cmpstrkwfc,s1,s2,n,cmporder_obverse) ;
    } /* end subroutine */
    int cmpstrkwøfcr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnø(cmpstrkwfc,s1,s2,n,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */


