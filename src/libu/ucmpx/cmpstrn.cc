/* cmpstrn SUPPORT (Compre-String-Maximum) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* c-string comparisons w/ maximum length and case variations */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

/* revision history:

	= 1998-09-10, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Group:
	cmpstrn

	Description:
	This subroutine performs a c-string (w/ maximum length)
	comparison using three types of comparisons of the characters.
	The three comparison types are:
		1. none			(b)
		2. case-insensitibity	(i)
		3. case-folding		(f)

	Synopsis:
	int cmpstrnbc(cchar *e1p,cchar *e2p,int n) noex
	int cmpstrnic(cchar *e1p,cchar *e2p,int n) noex
	int cmpstrnfc(cchar *e1p,cchar *e2p,int n) noex

	Arguments:
	e1p		c-string first
	e2p		c-string second
	n		maximum number of characters to compare

	Returns:
	>0		first c-string is greater than the second
	==0		both c-strings are equal
	<0		first c-string is less than the second

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usys.h>		/* LIBU |cmpstr(3u)| + |cmpstrn(3u)| */
#include	<usupport.h>		/* LIBU |toxc(3u)| */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */
#include	<cmporders.h>		/* LIBU */
#include	<deb.hh>		/* LIBU */

#include	"cmpstrn.h"		/* µCMP */

import deb ;				/* debugging */

/* local defines */

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif


/* imported namespaces */

using libu::tobc ;			/* subroutine */
using libu::touc ;			/* subroutine */
using libu::tofc ;			/* subroutine */


/* local typedefs */

typedef cmporders	co ;

extern "C" {
    typedef int (*toxc_f)(int) noex ;
    typedef int (*cmpn_f)(cchar *,cchar *,int) noex ;
} /* end extern (C) */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local int cmpstrnxc(toxc_f,ccharp,ccharp,int) noex ;
local int cmpstrnøc(cmpn_f,ccharp,ccharp,int,cmporders) noex ;


/* local variables */


/* exported variables */


/* local variables */

cbool			f_debug		= CF_DEBUG ;


/* exported variables */


/* exported subroutines */

int cmpstrnbc(cchar *s1,cchar *s2,int n) noex {
        int             rc = 0 ;
	DEBPRINTF("ent\n") ;
        if (s1 && s2) ylikely {
            rc = cmpstrn(s1,s2,n) ;
        } /* end if (non-null) */
        return rc ;
} /* end subroutine (cmpstrnbc) */

int cmpstrnic(cchar *e1p,cchar *e2p,int n) noex {
	DEBPRINTF("ent\n") ;
        return cmpstrnxc(touc,e1p,e2p,n) ;
} /* end subroutine (cmpstrnic) */

int cmpstrnfc(cchar *e1p,cchar *e2p,int n) noex {
	DEBPRINTF("ent\n") ;
        return cmpstrnxc(tofc,e1p,e2p,n) ;
} /* end subroutine (cmpstrnfc) */

int cmpstrnbco(cchar *e1p,cchar *e2p,int n) noex {
    	return (+ cmpstrnbc(e1p,e2p,n)) ;
} /* end subroutine */

int cmpstrnbcr(cchar *e1p,cchar *e2p,int n) noex {
    	return (- cmpstrnbc(e1p,e2p,n)) ;
} /* end subroutine */

int cmpstrnico(cchar *e1p,cchar *e2p,int n) noex {
    	return (+ cmpstrnic(e1p,e2p,n)) ;
} /* end subroutine */

int cmpstrnicr(cchar *e1p,cchar *e2p,int n) noex {
    	return (- cmpstrnic(e1p,e2p,n)) ;
} /* end subroutine */

int cmpstrnfco(cchar *e1p,cchar *e2p,int n) noex {
    	return (+ cmpstrnfc(e1p,e2p,n)) ;
} /* end subroutine */

int cmpstrnfcr(cchar *e1p,cchar *e2p,int n) noex {
    	return (- cmpstrnfc(e1p,e2p,n)) ;
} /* end subroutine */

int cmpstrnøcbco(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøc(cmpstrnbc,s1,s2,n,cmporder_obverse) ;
} /* end subroutine */

int cmpstrnøcbcr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøc(cmpstrnbc,s1,s2,n,cmporder_reverse) ;
} /* end subroutine */

int cmpstrnøcico(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøc(cmpstrnic,s1,s2,n,cmporder_obverse) ;
} /* end subroutine */

int cmpstrnøcicr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøc(cmpstrnic,s1,s2,n,cmporder_reverse) ;
} /* end subroutine */

int cmpstrnøcfco(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøc(cmpstrnfc,s1,s2,n,cmporder_obverse) ;
} /* end subroutine */

int cmpstrnøcfcr(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrnøc(cmpstrnfc,s1,s2,n,cmporder_reverse) ;
} /* end subroutine */


/* local subroutines */

local int cmpstrnxc(toxc_f tox,cchar *e1p,cchar *e2p,int n) noex {
        int             rc = 0 ;
	DEBPRINTF("ent\n") ;
        if (e1p && e2p) ylikely {
            int ch1, ch2 ;
            for (int i = 0 ; (i < n) ; i += 1) {
                ch1 = mkchar(*e1p++) ;
                ch2 = mkchar(*e2p++) ;
                rc = tox(ch1) - tox(ch2) ;
                if (rc || !ch1 || !ch2) break ;
            } /* end for */
        } /* end if (non-null) */
	DEBPRINTF("ret rc=%d\n",rc) ;
        return rc ;
} /* end subroutine cmpstrnxc) */

local int cmpstrnøc(cmpn_f fun,cchar *s1,cchar *s2,int n,co fo) noex {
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
		    } /* end if (comparision order) */
		}
	    }
	} /* end if */
	return rc ;
} /* end subroutine (strxcmp) */


