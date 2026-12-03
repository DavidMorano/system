/* strcpyw SUPPORT (String-Write-Copy) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* copy a counted source c-string to a destination buffer */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-10-13, David A­D­ Morano
	Originally written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	strcpyw{x}

	Description:
	These subroutines copy a source counted-string to a non-counted
	destination buffer.  If you need something that prevents
	overflow in a counted-buffer destination, look elsewhere.
	The destination buffer is always NUL-terminated.

	Synopsis:
	char *strcpyw(char *dbuf,int n,cchar *sp ...,int sl) noex
	char *strcpyw{x}(char *dbuf,cchar *sp ...,int sl) noex

	Arguments:
	n		number of source c-strings
	{x}		one of: 1, 2, 3, 4, 5, 6
	dbuf		destination buffer (not counted)
	sp		source c-string pointer
	sl		source c-string length

	Returns:
	-		pointer to the character following the last copied

	Notes:
	The count of the last source c-string only applies to the last
	source c-string.  Any intermediate source c-strings must be 
	NUL-terminated (since no count applies to them).

	Note (2026-10-10):
	This subroutine |strcpyw(3u)| is quite famous now.  Just
	saying.  Ya, it took me all of these years to say it.  I
	do not remember when I first wrote this subroutine, but it
	must have been in the early 1990s or possibly the late
	1980s.  More power to this subroutine!

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |stpcpy(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"strcpyw.h"


/* local defines */


/* local namespaces */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local inline char *srscpy(char *dp,cchar *sp,int sl) noex {
	while (sl-- && *sp) *dp++ = *sp++ ;
	return dp ;
} /* end subroutine (srscpy) */


/* local variables */


/* exported variables */


/* exported subroutines */

char *strcpyw1(char *dp,
		cc *s1,int sl) noex {
	return strcpywx(dp,1,s1,sl) ;
} /* end subroutine (strcpyw1) */

char *strcpyw2(char *dp,
		cc *s1,cc *s2,int sl) noex {
	return strcpywx(dp,2,s1,s2,sl) ;
} /* end subroutine (strcpyw2) */

char *strcpyw3(char *dp,
		cc *s1,cc *s2,cc *s3,int sl) noex {
	return strcpywx(dp,3,s1,s2,s3,sl) ;
} /* end subroutine (strcpyw3) */

char *strcpyw4(char *dp,
		cc *s1,cc *s2,cc *s3,cc *s4,int sl) noex {
	return strcpywx(dp,4,s1,s2,s3,s4,sl) ;
} /* end subroutine (strcpyw4) */

char *strcpyw5(char *dp,
		cc *s1,cc *s2,cc *s3,cc *s4,cc *s5,int sl) noex {
	return strcpywx(dp,5,s1,s2,s3,s4,s5,sl) ;
} /* end subroutine (strcpyw5) */

char *strcpyw6(char *dp,
		cc *s1,cc *s2,cc *s3,cc *s4,cc *s5,cc *s6,int sl) noex {
	return strcpywx(dp,6,s1,s2,s3,s4,s5,s6,sl) ;
} /* end subroutine (strcpyw6) */

char *strcpywx(char *dp,int n,...) noex {
	va_list		ap ;
	if (dp) ylikely {
	    va_beg(ap,n) ;
	    if (n > 1) {
	        for (int i = 0 ; i < (n - 1) ; i += 1) {
	            ccp sp = (cchar *)	va_arg(ap,char *) ;
		    if (! sp) break ;
		    dp = stpcpy(dp,sp) ;
		} /* end for */
	    } /* end if */
	    if (n > 0) {
		{
	            ccp sp = (cchar *)	va_arg(ap,char *) ;
	            int	sl = (int)	va_arg(ap,int) ;
		    if (sp) {
		        dp = srscpy(dp,sp,sl) ;
		    }
		} /* end */
	    } /* end for */
	    *dp = eos ;
	    va_end(ap) ;
	} /* end if (non-null) */
	return dp ;
} /* end subroutine (strcpywx) */


