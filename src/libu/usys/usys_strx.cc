/* usys_strx SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* UNIX® system emulated support */
/* version %I% last-modified %G% */


/* revision history:

	= 2001-04-11, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 2001 David A-D- Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	usys_strx

  	Description:
	These are a part of a group of subroutines that hould have 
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
    	char *rp = nullptr ;
	if (sp) {
    	    rp = strpbrk(sp,sc) ;
	} /* end if (non-null) */
    	return rp ;
} /* end subroutine */

char *strcpyn	(char *rbuf,ccharp sp,int n)	noex {
    	char *rp = nullptr ;
	if (rbuf && sp && (n > 0)) {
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
	if (dp) {
	    if (n > 0) {
    	        csize nsz = size_t(n) ;
	        memset(dp,ch,nsz) ;
	        dp += n ;
	    } /* end */
	} /* end if (non-null) */
	return dp ;
} /* end subroutine (strsetn) */

char *strsetw(char *dp,int ch,int n) noex {
    	if (dp) {
	    dp = strsetn(dp,ch,n) ;
	    *dp = eos ;
	} /* end if (non-null) */
	return dp ;
} /* end subroutine (strsetw) */


