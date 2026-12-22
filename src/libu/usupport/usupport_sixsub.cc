/* usupport_sixsub SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find the string-index of a sub-stringin the given c-string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-23, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	si{x}sub{y}c
	si{x}sub{y}c

	Description:
	This subroutine determines if the parameter string (argument
	'ss') is or is not in the buffer specified by the first two
	arguments.  This subroutine either returns (-1) or it returns
	the character position in the buffer of where the string
	starts.

	Synopsis:
	int si{x}sub{y}c(cchar *sp,int sl,cchar *ss) noex
	int si{x}sub{y}c(cchar *sp,int sl,cchar *ss) noex

	Arguments:
	{x}	one of: o, r
	{y}	one of: b, i, f
	sp	counted cstring to be examined pointer
	sl	counted cstring to be examined length
	ss	c-string to search for

	Returns:
	>=0	index of found substring
	<0	substring not found

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usupport_toxc.hh"
#include	"usupport_cmpstrn.hh"
#include	"usupport_sixsub.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */


/* imported namespaces */

using libu::tobc ;			/* subroutine */
using libu::touc ;			/* subroutine */
using libu::tofc ;			/* subroutine */
using libu::cmpstrnbc ;			/* subroutine */
using libu::cmpstrnic ;			/* subroutine */
using libu::cmpstrnfc ;			/* subroutine */


/* local typedefs */

extern "C" {
    typedef int (*toxc_f)	(int) noex ;
    typedef int (*cmpn_f)	(cchar *,cchar *,int) noex ;
} /* end extern (C) */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct sixer {
        toxc_f		toxc ;
        cmpn_f		cmpn ;
	sixer(toxc_f t,cmpn_f c) noex : toxc(t), cmpn(c) { } ;
        int obverse	(ccharp,int,ccharp) noex ;
        int reverse	(ccharp,int,ccharp) noex ;
    } ; /* end struct (sixer) */
} /* end namespace */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

namespace libu {
    int siosubbc(cchar *sp,int sl,cchar *ss) noex {
    	int		si = -1 ;
	if (sp && ss) ylikely {
	    if (sl >= 0) {
	        if (syshas.strnstr) {
	            if (cc *tp = strsubn(sp,ss,sl)) {
		        si = intconv(tp - sp) ;
	            } /* end */
	        } else {
		    sixer so(tobc,cmpstrnbc) ;
	            si = so.obverse(sp,sl,ss) ;
	        } /* end if_constexpr (f_strnstr) */
	    } else {
	        if (cc *tp = strsub(sp,ss)) {
		    si = intconv(tp - sp) ;
	        } /* end */
	    } /* end if (length given or not) */
	} /* end if (non-null) */
	return si ;
    } /* end subroutine (siosubbc) */
    int siosubic(cchar *sp,int sl,cchar *ss) noex {
    	sixer so(touc,cmpstrnic) ;
	return so.obverse(sp,sl,ss) ;
    } /* end subroutine (siosubic) */
    int siosubfc(cchar *sp,int sl,cchar *ss) noex {
    	sixer so(tofc,cmpstrnfc) ;
	return so.obverse(sp,sl,ss) ;
    } /* end subroutine (siosubfc) */
} /* end nmaespace (libu) */

namespace libu {
    int sirsubbc(cchar *sp,int sl,cchar *ss) noex {
    	sixer so(tobc,cmpstrnbc) ;
	return so.reverse(sp,sl,ss) ;
    } /* end subroutine (sirsubbc) */
    int sirsubic(cchar *sp,int sl,cchar *ss) noex {
    	sixer so(touc,cmpstrnic) ;
	return so.reverse(sp,sl,ss) ;
    } /* end subroutine (sirsubic) */
    int sirsubfc(cchar *sp,int sl,cchar *ss) noex {
    	sixer so(tofc,cmpstrnfc) ;
	return so.reverse(sp,sl,ss) ;
    } /* end subroutine (sirsubfc) */
} /* end nmaespace (libu) */


/* local subroutines */

int sixer::obverse(cchar *sp,int µsl,cchar *ss) noex {
	int		i{} ; /* used-afterwards */
	bool		f = false ;
	if (int sl ; ss && ((sl = getlenstr(sp,µsl)) > 0)) {
	    if (cint sslen = lenstr(ss) ; sslen <= sl) ylikely {
	        cint chx_ss = toxc(ss[0] & UCHAR_MAX) ;
	        for (i = 0 ; i <= (sl - sslen) ; i += 1) {
		    if (toxc(sp[i] & UCHAR_MAX) == chx_ss) {
	                if ((f = (cmpn((sp + i),ss,sslen) == 0))) break ;
		    }
	        } /* end for */
	    } /* end if (possible) */
	} /* end if (getlenstr) */
	return (f) ? i : -1 ;
} /* end method (sixer::obverse) */

int sixer::reverse(cchar *sp,int µsl,cchar *ss) noex {
	int		i{} ; /* used-afterwards */
	bool		f = false ;
	if (int sl ; ss && ((sl = getlenstr(sp,µsl)) > 0)) {
	    if (cint sslen = lenstr(ss) ; sslen <= sl) ylikely {
	        cint chx_ss = toxc(ss[0] & UCHAR_MAX) ;
	        for (i = (sl - sslen) ; i >= 0 ; i -= 1) {
		    if (toxc(sp[i] & UCHAR_MAX) == chx_ss) {
	                if ((f = (cmpn((sp + i),ss,sslen) == 0))) break ;
		    }
	        } /* end for */
	    } /* end if (possible) */
	} /* end if (getlenstr) */
	return (f) ? i : -1 ;
} /* end method (sixer::reverse) */


