/* cmpstrkn SUPPORT */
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
	cmpstrkn

	Description:
	This subroutine makes a comparison of the key of a string
	that looks like a SHELL variable assignment.  For example,
	consider the following compound string:
		A=the_dog_house
	The 'A' would be the key, and the part 'the_dog_house' is
	the value.

	Synopsis:
	int cmpstrkn{x}c(cchar *e1p,cchar *e2p,int n) noex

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
#include	<climits>		/* CSTD |UCHAR_MAX| */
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
#include	"usupport_cmpstrkn.hh"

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

local inline int getn(ccharp,ccharp,int) noex ;
local inline int mkch(int) noex ;
local int cmpstrknx(toxc_f,ccharp,ccharp,int) noex ;
local int cmpstrnøx(cmpx_f,ccharp,ccharp,int,cmporders) noex ;


/* local variables */


/* exported variables */


/* exported subroutines */

namespace libu {
    int cmpstrknbc(cchar *e1p,cchar *e2p,int n) noex {
	return cmpstrknx(tobc,e1p,e2p,n) ;
    } /* end subroutine */
    int cmpstrknic(cchar *e1p,cchar *e2p,int n) noex {
	return cmpstrknx(touc,e1p,e2p,n) ;
    } /* end subroutine */
    int cmpstrknfc(cchar *e1p,cchar *e2p,int n) noex {
	return cmpstrknx(tofc,e1p,e2p,n) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrknbco(cchar *s1,cchar *s2,int n) noex {
	return (+ cmpstrknbc(s1,s2,n)) ;
    } /* end subroutine */
    int cmpstrknbcr(cchar *s1,cchar *s2,int n) noex {
	return (- cmpstrknbc(s1,s2,n)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrknico(cchar *s1,cchar *s2,int n) noex {
    	return (+ cmpstrknic(s1,s2,n)) ;
    } /* end subroutine */
    int cmpstrknicr(cchar *s1,cchar *s2,int n) noex {
    	return (- cmpstrknic(s1,s2,n)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrknfco(cchar *s1,cchar *s2,int n) noex {
    	return (+ cmpstrknfc(s1,s2,n)) ;
    } /* end subroutine */
    int cmpstrknfcr(cchar *s1,cchar *s2,int n) noex {
    	return (- cmpstrknfc(s1,s2,n)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrknøbco(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøx(cmpstrknbc,s1,s2,n,cmporder_obverse) ;
    } /* end subroutine */
    int cmpstrknøbcr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøx(cmpstrknbc,s1,s2,n,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrknøico(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøx(cmpstrknic,s1,s2,n,cmporder_obverse) ;
    } /* end subroutine */
    int cmpstrknøicr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøx(cmpstrknic,s1,s2,n,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrknøfco(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøx(cmpstrknfc,s1,s2,n,cmporder_obverse) ;
    } /* end subroutine */
    int cmpstrknøfcr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøx(cmpstrknfc,s1,s2,n,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */


/* local subroutines */

local inline int getn(cchar *s1,cchar *s2,int n) noex {
	if (n < 0) {
	    cint n1 = lenstr(s1) ;
	    cint n2 = lenstr(s2) ;
	    n = min(n1,n2) ;
	} /* end if */
	return n ;
} /* end subroutine (getn) */

local inline int mkch(int ch) noex {
    	ch &= UCHAR_MAX ;
    	if (ch == '=') {
	    ch = eos ;
	} /* end */
    	return ch ;
} /* end subroutine (mkch) */

local int cmpstrknx(toxc_f tox,cchar *e1p,cchar *e2p,int µn) noex {
	int		rc = 0 ;
	if (e1p && e2p) ylikely {
	    if (int n ; (n = getn(e1p,e2p,µn)) > 0) ylikely {
	        int ch1, ch2 ;
	        for (int i = 0 ; i < n ; i += 1) {
		    ch1 = mkch(*e1p++) ;
                    ch2 = mkch(*e2p++) ;
                    rc = tox(ch1) - tox(ch2) ;
		    if (rc || !ch1 || !ch2) break ;
                } /* end for */
	    } /* end block */
	} /* end if (non-null) */
	return rc ;
} /* end subroutine (cmpstrknx) */

local int cmpstrnøx(cmpx_f fun,cchar *s1,cchar *s2,int n,co fo) noex {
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
} /* end subroutine (cmpstrnøx) */


