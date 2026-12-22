/* usys_strx SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* miscellaneous (XXX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	strbrk
	strcpyn
	strcpyw
	strsetn
	strsetw
	strcpyw

  	Description:
	These are a part of a group of subroutines that should have 
	always been available in all POSIX-like systems.

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |strpbrk(3c)| + |stpcpy(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_strx.h"


char *strbrk	(cchar *sp,cchar *sc)		noex {
    	charp rp = nullptr ;
	if (sp) ylikely {
    	    rp = strpbrk(sp,sc) ;
	} /* end if (non-null) */
    	return rp ;
} /* end subroutine */

char *strstrn	(cchar *sp,cchar *ss,int n)	noex {
	charp rp = nullptr ;
    	if (sp && ss) {
	    if (n >= 0) {
    	        csize nsize = size_t(n) ;
	        rp = strnstr(sp,ss,nsize) ;
	    } else {
	        rp = strstr(sp,ss) ;
	    } /* end */
	} /* end if (non-null) */
    	return rp ;
} /* end subroutine strstrn) */

char *strcpyn	(char *rbuf,ccharp sp,int n)	noex {
    	charp rp = nullptr ;
	if (rbuf && sp && (n >= 0)) ylikely {
    	    csize nsz = size_t(n) ;
    	    rp = strncpy(rbuf,sp,nsz) ;
	} /* end if (non-null) */
    	return rp ;
} /* end subroutine */

char *strcpyw	(char *dp,cchar *sp,int sl) noex {
    	if (dp && sp) ylikely {
	    if (sl >= 0) {
	        while (sl-- && *sp) *dp++ = *sp++ ;
	        *dp = eos ;
	    } else {
	        dp = stpcpy(dp,sp) ;
	    } /* end if */
	} else {
	    dp = nullptr ;
	} /* end if (non-null) */
	return dp ;
} /* end subroutine (strcpyw) */

char *strsetn(char *dp,int ch,int n) noex {
	if (dp) ylikely {
	    if (n > 0) ylikely {
    	        csize nsz = size_t(n) ;
	        memset(dp,ch,nsz) ;
	        dp += n ;
	    } /* end */
	} /* end if (non-null) */
	return dp ;
} /* end subroutine (strsetn) */

char *strsetw(char *dp,int ch,int n) noex {
    	if (dp) ylikely {
	    dp = strsetn(dp,ch,n) ;
	    *dp = eos ;
	} /* end if (non-null) */
	return dp ;
} /* end subroutine (strsetw) */


