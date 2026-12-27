/* strnxsub SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find a substring withint a given counted c-string */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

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
	either searching forward (obverse) or backward (reverse).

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
#include	<climits>		/* CSTD |UCHAR_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |strstr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usupport.h>		/* LIBU */
#include	<strnul.hh>		/* LIBU */
#include	<ucmpx.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */
#include	<deb.hh>		/* LIBU */

#include	"strnxsub.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */
import deb ;				/* debugging */

/* local defines */

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif


/* local namespaces */

using libu::tobc ;			/* subroutine */
using libu::touc ;			/* subroutine */
using libu::tofc ;			/* subroutine */


/* local typedefs */

extern "C" {
    typedef int (*toxc_f)(int) noex ;
    typedef int (*cmpx_f)(cchar *,cchar *,int) noex ;
} /* end extern (C) */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct strnxer {
	toxc_f		toxc ;
    	cmpx_f		cmpx ;
	strnxer(cmpx_f c,toxc_f t = nullptr) noex : cmpx(c), toxc(t) { } ;
	char *obverse(cchar *,int,cchar *,int) noex ;
	char *reverse(cchar *,int,cchar *) noex ;
    } ; /* end struct (strnxer) */
} /* end namespace */


/* forward references */


/* local variables */

cbool			f_debug		= CF_DEBUG ;


/* exported variables */


/* exported subroutines */

/* obverse - case-base */
char *strnosubbc(cchar *sp,int sl,cchar *ss) noex {
	char		*rp = nullptr ;
	if_conex (f_debug) {
	    strnul ts(sp,sl) ;
	    DEBPRINTF("ent s=%s ss=%s\n",ccp(ts),ss) ;
	} /* end if (debugging) */
	if (sp && ss) ylikely {
	    if (sl >= 0) {
		if (syshas.strnstr) {
		    rp = strstrn(sp,ss,sl) ;
		} else {
		    if (cint n = lenstr(ss) ; n > 0) {
		        strnxer	so(cmpstrnbc,tobc) ;
	                rp = so.obverse(sp,sl,ss,n) ;
		    } else {
	    	        rp = charp(sp) ;
	            } /* end if (positive) */
		} /* end if (syshas.strnstr) */
	    } else {
	        rp = strstr(sp,ss) ;
	    } /* end if */
	} /* end if (non-null) */
	if (rp) DEBPRINTF("rp=%s\n",rp) ;
	DEBPRINTF("ret f=%u\n",(!rp)) ;
	return rp ;
} /* end subroutine (strnosubbc) */

/* obverse - case-insensitive  */
char *strnosubic(cchar *sp,int sl,cchar *ss) noex {
	char		*rp = nullptr ;
	if_conex (f_debug) {
	    strnul ts(sp,sl) ;
	    DEBPRINTF("ent s=%s ss=%s\n",ccp(ts),ss) ;
	} /* end if (debugging) */
	if (sp && ss) ylikely {
	    if (cint n = lenstr(ss) ; n > 0) {
		strnxer	so(cmpstrnic,touc) ;
		rp = so.obverse(sp,sl,ss,n) ;
	    } else {
		rp = charp(sp) ;
	    } /* end if (positive) */
	} /* end if (non-null) */
	if (rp) DEBPRINTF("rp=%s\n",rp) ;
	DEBPRINTF("ret f=%u\n",(!rp)) ;
	return rp ;
} /* end subroutine (strnosubic) */

/* obverse - case-fold */
char *strnosubfc(cchar *sp,int sl,cchar *ss) noex {
	char		*rp = nullptr ;
	if_conex (f_debug) {
	    strnul ts(sp,sl) ;
	    DEBPRINTF("ent s=%s ss=%s\n",ccp(ts),ss) ;
	} /* end if (debugging) */
	if (sp && ss) ylikely {
	    if (cint n = lenstr(ss) ; n > 0) {
	        strnxer	so(cmpstrnfc,tofc) ;
	        rp = so.obverse(sp,sl,ss,n) ;
	    } else {
		rp = charp(sp) ;
	    } /* end if (positive) */
	} /* end if (non-null) */
	if (rp) DEBPRINTF("rp=%s\n",rp) ;
	DEBPRINTF("ret f=%u\n",(!rp)) ;
    	return rp ;
} /* end subroutine (strnosubfc) */

/* reverse - case-base */
char *strnrsubbc(cchar *sp,int sl,cchar *ss) noex {
	strnxer	so(cmpstrnbc,tobc) ;
	DEBPRINTF("ent\n") ;
	return so.reverse(sp,sl,ss) ;
} /* end subroutine (strnrsubbc) */

/* reverse - case-insensitive */
char *strnrsubic(cchar *sp,int sl,cchar *ss) noex {
	strnxer	so(cmpstrnic,touc) ;
	DEBPRINTF("ent\n") ;
	return so.reverse(sp,sl,ss) ;
} /* end subroutine (strnrsubic) */

/* reverse - case-fold */
char *strnrsubfc(cchar *sp,int sl,cchar *ss) noex {
	strnxer	so(cmpstrnfc,tofc) ;
	DEBPRINTF("ent\n") ;
	return so.reverse(sp,sl,ss) ;
} /* end subroutine (strnrsubfc) */


/* local subroutines */

char *strnxer::obverse(cchar *sp,int µsl,cchar *ss,int n) noex {
	char		*rp = nullptr ;
	if (cint sl = getlenstr(sp,µsl) ; sl >= n) ylikely {
            cint        chx_ss = toxc(ss[0] & UCHAR_MAX) ;
            int         i ; /* used-afterwards */
            bool        f = false ;
            for (i = 0 ; i <= (sl - n) ; i += 1) {
		if (toxc(sp[i] & UCHAR_MAX) == chx_ss) {
                    f = (cmpx((sp + i),ss,n) == 0) ;
                    if (f) break ;
                } /* end if */
            } /* end for */
	    if (f) rp = charp(sp + i) ;
        } /* end if (getlenstr) */
	return rp ;
} /* end method (strnxer::obverse) */

char *strnxer::reverse(cchar *sp,int µsl,cchar *ss) noex {
	char		*rsp = nullptr ;
	bool		f = false ;
	DEBPRINTF("ent ss=%s\n",ss) ;
	if (int sl ; ss && (sl = getlenstr(sp,µsl)) >= 0) ylikely {
	    if (cint n = lenstr(ss) ; (n > 0) && (sl >= n)) ylikely {
                cint chx_ss = toxc(ss[0] & UCHAR_MAX) ;
		for (rsp = charp((sp + sl) - n) ; rsp >= sp ; rsp -= 1) {
		    if (toxc(*rsp & UCHAR_MAX) == chx_ss) {
	                f = (cmpx(rsp,ss,n) == 0) ;
	                if (f) break ;
		    } /* end if (character match) */
	        } /* end for */
	    } /* end if (lenstr) */
	} /* end if (getlenstr) */
	DEBPRINTF("ret f=%u\n",f) ;
	if (f) DEBPRINTF("rp=%s\n",rsp) ;
	return (f) ? rsp : nullptr ;
} /* end method (strnxer::reverse) */


