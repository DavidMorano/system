/* strnxsub SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find a substring withint a given counted c-string */
/* version %I% last-modified %G% */


/* revision history:

	= 1999-06-08, David A­D­ Morano
	This code was originally written for some reason.

*/

/* Copyright © 1999 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	strnosub
	strnrsub

	Description:
	These subroutines search for a substring within a given c-string,
	either searching forward or backwards.

	Synopsis:
	char *strnosub(cchar *sp,int sl,cchar *ss) noex
	char *strnrsub(cchar *sp,int sl,cchar *ss) noex

	Arguments:
	sp		test c-string pointer
	sl		test c-string length
	ss		sub-string to test for

	Returns:
	-		pointer to the beginning of the found substring
	nullptr		the substring was not found

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |strstr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<ucmpx.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"strnosubx.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */


/* local namespaces */

using libu::tobc ;			/* subroutine */
using libu::touc ;			/* subroutine */
using libu::tofc ;			/* subroutine */
using libu::comstrbc ;			/* subroutine */
using libu::comstric ;			/* subroutine */
using libu::comstrfc ;			/* subroutine */


/* local typedefs */

extern "C" {
    typedef int (*toxc_f)(int) noex ;
    typedef int (*comx_f)(cchar *,cchar *,int) noex ;
} /* end extern (C) */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct strnoer {
	toxc_f		toxc ;
    	comx_f		comx ;
	strnoer(toxc_f t,comx_f n) noex : toxc(t), comx(n) { } ;
	char *strnosubx(cchar *,int,cchar *,int) noex ;
    } ; /* end struct (strnoer) */
} /* end namespace */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

char *strnosub(cchar *sp,int sl,cchar *ss) noex {
    	char		*rsp = nullptr ;
	if (sp && ss) ylikely {
	    rsp = strstrn(sp,ss,sl) ;
	} /* end if (non-null) */
    	return rsp ;
} /* end subroutine (strnosub) */

char *strnrsub(cchar *sp,int sl,cchar *ss) noex {
	char		*rsp = nullptr ;
	bool		f = false ;
	if (int sl ; ss && (sl = getlenstr(sp)) >= 0) ylikely {
	    if (cint n = lenstr(ss) ; sl >= n) ylikely {
		for (rsp = charp((sp + sl) - n) ; rsp >= sp ; rsp -= 1) {
	            f = (cmpstrn(rsp,ss,n) == 0) ;
	            if (f) break ;
	        } /* end for */
	    } /* end if (lenstr) */
	} /* end if (getlenstr) */
	return (f) ? rsp : nullptr ;
} /* end subroutine (strnrsub) */


char *strnbasesub(cchar *sp,int sl,cchar *ss) noex {
	char		*rp = nullptr ;
	if (sp && ss) ylikely {
	    if (sl >= 0) {
		if (syshas.strnstr) {
		    rp = strstrn(sp,ss,sl) ;
		} else {
		    if (cint sslen = lenstr(ss) ; sslen > 0) {
		        strnoer	so(tobc,comstrbc) ;
	                rp = so.strnosubx(sp,sl,ss,sslen) ;
		    } else {
	    	        rp = charp(sp) ;
	            } /* end if (positive) */
		} /* end if (syshas.strnstr) */
	    } else {
	        rp = strstr(sp,ss) ;
	    } /* end if */
	} /* end if (non-null) */
	return rp ;
} /* end subroutine (strnbasesub) */

char *strncasesub(cchar *sp,int sl,cchar *ss) noex {
	char		*rp = nullptr ;
	if (sp && ss) ylikely {
	    if (cint sslen = lenstr(ss) ; sslen > 0) {
		strnoer	so(touc,comstric) ;
		rp = so.strnosubx(sp,sl,ss,sslen) ;
	    } else {
		rp = charp(sp) ;
	    } /* end if (positive) */
	} /* end if (non-null) */
	return rp ;
} /* end subroutine (strncasesub) */

char *strnfoldsub(cchar *sp,int sl,cchar *ss) noex {
	char		*rp = nullptr ;
	if (sp && ss) ylikely {
	    if (cint sslen = lenstr(ss) ; sslen > 0) {
	        strnoer	so(tofc,comstrfc) ;
	        rp = so.strnosubx(sp,sl,ss,sslen) ;
	    } else {
		rp = charp(sp) ;
	    } /* end if (positive) */
	} /* end if (non-null) */
    	return rp ;
} /* end subroutine (strnfoldsub) */


/* local subroutines */

char *strnoer::strnosubx(cchar *sp,int µsl,cchar *ss,int sslen) noex {
	char		*rp = nullptr ;
	if (cint sl = getlenstr(sp,µsl) ; sl >= sslen) ylikely {
	    int ch = mkchar(ss[0]) ;
	    {
                cint        chx_ss = toxc(ch) ;
                int         i ; /* used-afterwards */
                bool        f = false ;
                for (i = 0 ; i <= (sl - sslen) ; i += 1) {
		    if (ch = mkchar(sp[i]) ; toxc(ch) == chx_ss) {
                        cint m = comx((sp + i),ss,sslen) ;
                        f = (m == sslen) ;
                        if (f) break ;
                    } /* end if */
                } /* end for */
	        if (f) rp = charp(sp + i) ;
	    } /* end block */
        } /* end if (getlenstr) */
	return rp ;
} /* end method (strnoer::strnosubx) */


