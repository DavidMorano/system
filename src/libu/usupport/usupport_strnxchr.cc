/* suupport_strnxchr SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find a character in a counted c-string */
/* version %I% last-modified %G% */

#define	CF_STRCHR	1		/* use |strchr(3c)| */
#define	CF_STRRCHR	1		/* use |strrchr(3c)| */
#define	CF_MEMCHR	1		/* use |memchr(3c)| */

/* revision history:

	= 1999-06-08, David A­D­ Morano
	This subroutine was written again for Rightcore Network
	Services (RNS).

*/

/* Copyright © 1999 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	strnochr
	strnrchr

	Description:
	Yes, this is quite the same as |strchr(3c)| except that a
	length of the test string (the first argument) can be given.

	Synopsis:
	char *strnochr(cchar *sp,int sl,int ch) noex
	char *strnrchr(cchar *sp,int sl,int ch) noex

	Arguments:
	sp		string to search through
	sl		maximum number of character to search
	ch		the character to search for

	Returns:
	-		address of found character or |nullptr| if not found

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD |UCHAR_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |strchr(3c)| + |strrchr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usupport_strnxchr.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */

#ifndef	CF_STRCHR
#define	CF_STRCHR	0
#endif
#ifndef	CF_STRRCHR
#define	CF_STRRCHR	0
#endif
#ifndef	CF_MEMCHR
#define	CF_MEMCHR	0
#endif


/* imported namespaces */


/* local typedefs */


/* external subroutines */


/* external subroutines */


/* local structures */


/* forward references */


/* local variables */

cbool		f_strchr	= CF_STRCHR ;
cbool		f_strrchr	= CF_STRRCHR ;
cbool		f_memchr	= CF_MEMCHR ;


/* exported variables */


/* exported subroutines */

namespace libu {
    char *strnochr(cchar *sp,int sl,int sch) noex {
	char		*rsp = nullptr ;
	if (sp) ylikely {
	    sch &= UCHAR_MAX ;
	    if (sl >= 0) {
		if_conex (f_memchr) {
		    rsp = strnochr_pos(sp,sl,sch) ;
		} else {
	            cucharp lsp = cucharp(sp + sl) ;
		    cucharp usp = cucharp(sp) ;
	    	    bool f = false ;
	            for ( ; (usp < lsp) && *usp ; usp++) {
	                if ((f = (*usp == sch))) break ;
	            } /* end for */
		    if (f) rsp = charp(usp) ;
		} /* end if_conex (f_memchr) */
	    } else {
	        if_conex (f_strchr) {
	            rsp = strchr(sp,sch) ;
	        } else {
		    cucharp usp = cucharp(sp) ;
	    	    bool f = false ;
		    for ( ; *usp ; usp++) {
	                if ((f = (*usp == sch))) break ;
	            } /* end for */
		    if (f) rsp = charp(usp) ;
	        } /* end if_conex (f_strchr) */
	    } /* end if */
	} /* end if (non-null) */
	return rsp ;
    } /* end subroutine (strnochr) */
} /* end namespace (libu) */

namespace libu {
    char *strnrchr(cchar *sp,int sl,int sch) noex {
	char		*rsp = nullptr ;
	if (sp) ylikely {
	    sch &= UCHAR_MAX ;
	    if (sl >= 0) {
	        cucharp bsp = cucharp(sp) ;
	        cucharp usp = cucharp(sp + sl) ;
		bool f = false ;
	        while (--usp >= bsp) {
	            if ((f = (*usp == sch))) break ;
	        } /* end while */
		if (f) rsp = charp(usp) ;
	    } else {
		if_conex (f_strrchr) {
	            rsp = strrchr(sp,sch) ;
		} else {
	            sl = lenstr(sp) ;
		    rsp = strnrchr(sp,sl,sch) ;
		} /* end if_conex (f_strrchr) */
	    } /* end if */
	} /* end if (non-null) */
	return rsp ;
    } /* end subroutine (strnrchr) */
} /* end namespace (libu) */


