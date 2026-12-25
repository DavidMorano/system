/* usys_snwcpy SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* miscellaneous (SNX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-06-16, David A­D­ Morano
	This subroutine was written to get some commonality across
	our most used operating systems. 

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	snwcpy

	Description:
	These are string-copy operations.

	Synopsis:
	int snwcpy(char *dp,int dl,cchar *sp,int sl = -1) noex

	Arguments:
	dp		destination buffer pointer
	dl		destination buffer length
	sp		source c-string pointer
	sl		source c-string length

	Retunrs:
	>=0		bytes written to destiantion buffer
	<0		error (system-return)

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* |getprogname(3c)| |execname(3c) */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usysrets.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_strx.h"		/* |strcpyw(3usys)| */
#include	"usys_snx.hh"		/* |snwcpy(3usys)| */
#include	"usys_snwcpy.hh"


namespace usys {
    int snwcpy(char *dp,int dl,cchar *sp,int sl) noex {
	int		rs = SR_FAULT ;
	if (dp && sp) ylikely {
	    if (dl >= 0) {
	        if (sl >= 0) {
	            if (sl > dl) {
	                rs = sncpy1(dp,dl,sp) ;
	            } else {
	                rs = intconv(strcpyw(dp,sp,sl) - dp) ;
		    } /* end */
	        } else {
	            rs = sncpy1(dp,dl,sp) ;
	        } /* end */
	    } else {
	        rs = intconv(strcpyw(dp,sp,sl) - dp) ;
	    } /* end */
	} /* end if (non-null) */
	return rs ;
    } /* end subroutine (snwcpy) */
} /* end namespace (usys) */


