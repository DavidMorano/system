/* usupport_cmpstrk SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* c-string comparisons w/ case variations */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-09-10, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Group:
	cmpstrk

	Description:
	This subroutine makes a comparison of the key of a string
	that looks like a SHELL variable assignment.  For example,
	consider the following compound string:
		A=the_dog_house
	The 'A' would be the key, and the part 'the_dog_house' is
	the value.

	Synopsis:
	int cmpstrkbc(cchar *e1p,cchar *e2p) noex
	int cmpstrkic(cchar *e1p,cchar *e2p) noex
	int cmpstrkfc(cchar *e1p,cchar *e2p) noex

	Arguments:
	e1p		c-string pointer
	e2p		c-string pointer

	Returns:
	>0		the first key string is greater than the second
	0		the keys of the strings are equal
	<0		the first key is less than the second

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
#include	<cmporders.h>		/* LIBU */

#include	"usupport_toxc.hh"
#include	"usupport_cmpstrk.hh"


/* local defines */


/* imported namespaces */

using libu::tobc ;			/* subroutine */
using libu::touc ;			/* subroutine */
using libu::tofc ;			/* subroutine */


/* local typedefs */

typedef cmporders	co ;

extern "C" {
    typedef int (*toxc_f)	(int) noex ;
    typedef int (*cmpx_f)	(cchar *,cchar *) noex ;
} /* end extern (C) */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local inline int mkch(int) noex ;
local int cmpstrkx(toxc_f,ccharp,ccharp) noex ;
local int cmpstrøx(cmpx_f,ccharp,ccharp,cmporders) noex ;


/* local variables */


/* exported variables */


/* exported subroutines */

namespace libu {
    int cmpstrkbc(cchar *e1p,cchar *e2p) noex {
	return cmpstrkx(tobc,e1p,e2p) ;
    } /* end subroutine */
    int cmpstrkic(cchar *e1p,cchar *e2p) noex {
	return cmpstrkx(touc,e1p,e2p) ;
    } /* end subroutine */
    int cmpstrkfc(cchar *e1p,cchar *e2p) noex {
	return cmpstrkx(tofc,e1p,e2p) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkbco(cchar *s1,cchar *s2) noex {
	return (+ cmpstrkbc(s1,s2)) ;
    } /* end subroutine */
    int cmpstrkbcr(cchar *s1,cchar *s2) noex {
	return (- cmpstrkbc(s1,s2)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkico(cchar *s1,cchar *s2) noex {
    	return (+ cmpstrkic(s1,s2)) ;
    } /* end subrouine */
    int cmpstrkicr(cchar *s1,cchar *s2) noex {
    	return (- cmpstrkic(s1,s2)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkfco(cchar *s1,cchar *s2) noex {
    	return (+ cmpstrkfc(s1,s2)) ;
    } /* end subroutine */
    int cmpstrkfcr(cchar *s1,cchar *s2) noex {
    	return (- cmpstrkfc(s1,s2)) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkøbco(cchar *s1,cchar *s2) noex {
    	return cmpstrøx(cmpstrkbc,s1,s2,cmporder_obverse) ;
    } /* end subrouine */
    int cmpstrkøbcr(cchar *s1,cchar *s2) noex {
    	return cmpstrøx(cmpstrkbc,s1,s2,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkøico(cchar *s1,cchar *s2) noex {
    	return cmpstrøx(cmpstrkic,s1,s2,cmporder_obverse) ;
    } /* end subrouine */
    int cmpstrkøicr(cchar *s1,cchar *s2) noex {
    	return cmpstrøx(cmpstrkic,s1,s2,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    int cmpstrkøfco(cchar *s1,cchar *s2) noex {
    	return cmpstrøx(cmpstrkfc,s1,s2,cmporder_obverse) ;
    } /* end subroutine */
    int cmpstrkøfcr(cchar *s1,cchar *s2) noex {
    	return cmpstrøx(cmpstrkfc,s1,s2,cmporder_reverse) ;
    } /* end subroutine */
} /* end namespace (libu) */


/* local subroutines */

local inline int mkch(int ch) noex {
    	ch &= UCHAR_MAX ;
    	if (ch == '=') {
	    ch = eos ;
	} /* end */
    	return ch ;
} /* end subroutine (mkch) */

local int cmpstrkx(toxc_f tox,cchar *e1p,cchar *e2p) noex {
	int		rc = 0 ;
	if (e1p && e2p) ylikely {
	    int ch1, ch2 ;
	    forever {
		ch1 = mkch(*e1p++) ;
                ch2 = mkch(*e2p++) ;
                rc = tox(ch1) - tox(ch2) ;
		if (rc || !ch1 || !ch2) break ;
            } /* end forever */
	} /* end if (non-null) */
	return rc ;
} /* end subroutine (cmpstrkx) */

local int cmpstrøx(cmpx_f fun,cchar *s1,cchar *s2,co fo) noex {
    	int		rc = 0 ;
	if (s1 || s2) ylikely {
	    rc = +1 ;
	    if (s1) {
		rc = -1 ;
		if (s2) {
		    if (fo) {
		        rc = (- fun(s1,s2)) ;
		    } else {
		        rc = (+ fun(s1,s2)) ;
		    } /* end if (comparison-order) */
		}
	    }
	} /* end if */
	return rc ;
} /* end subroutine (cmpstrøx) */


