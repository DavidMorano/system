/* usys_strnx SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* C-language library-extension subroutines */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-23, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	strnochr_pos
	strnosub
	strnrsub
	strnsub

	Description:
	Try to find a character (or a substring) in the given counted
	c-string and return a pointer to that found character, if
	it is indeed found.

	Synopsis:
	char *strnochr_pos(cchar *sp,int sl,int sch) noex
	char *strnosub	(cchar *sp,int sl,cchar *ss) noex
	char *strnrsub	(cchar *sp,int sl,cchar *ss) noex
	char *strnsub	(cchar *sp,int sl,cchar *ss) noex

	Arguments:
	sp		test counted c-string pointer
	sl		test counted c-string length
	sch		character to search for
	ss		substring to search for

	Returns:
	-		pointer to found character
	nullptr		character was not found

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD |UCHAR_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |memchr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_strx.h"		/* |strstrn(3usys)| */
#include	"usys_cmpx.h"		/* |cmpstrn(3usys)| */
#include	"usys_strnx.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */


/* imported namespaces */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

charp strnochr_pos(ccharp sp,int sl,int sch) noex {
    	char *rsp = nullptr ;
	if (sp) ylikely {
	    csize msize = size_t(sl) ;
	    if (cchar *tp = charp(memchr(sp,sch,msize))) {
	        rsp = charp(tp) ;
		if (cint rl = intconv(tp - sp) ; rl > 0) {
		    if (lenstrx(sp,rl) < rl) rsp = nullptr ;
		}
	    } /* end if (hit) */
	} /* end if (non-null) */
	return rsp ;
} /* end subroutine (strnochr_pos) */

char *strnosub(cchar *sp,int sl,cchar *ss) noex {
    	char		*rsp = nullptr ;
	if (sp && ss) ylikely {
	    rsp = strstrn(sp,ss,sl) ;
	} /* end if (non-null) */
    	return rsp ;
} /* end subroutine (strnosub) */

char *strnrsub(cchar *sp,int µsl,cchar *ss) noex {
	char		*rsp = nullptr ;
	bool		f = false ;
	if (int sl ; ss && (sl = getlenstr(sp,µsl)) >= 0) ylikely {
	    if (cint n = lenstr(ss) ; (n > 0) && (sl >= n)) ylikely {
                cint chx_ss = (ss[0] & UCHAR_MAX) ;
		for (rsp = charp((sp + sl) - n) ; rsp >= sp ; rsp -= 1) {
		    if ((*rsp & UCHAR_MAX) == chx_ss) {
	                f = (cmpstrn(rsp,ss,n) == 0) ;
	                if (f) break ;
		    } /* end if (character match) */
	        } /* end for */
	    } /* end if (lenstr) */
	} /* end if (getlenstr) */
	return (f) ? rsp : nullptr ;
} /* end subroutine (strnrsub) */

char *strnsub(cchar *sp,int sl,cchar *ss) noex {
    	return strnosub(sp,sl,ss) ;
} /* snd subroutine */


