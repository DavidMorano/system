/* usys_six SUPPORT */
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
	usys_six

  	Description:
	These are a part of a group of subroutines that hould have 
	always been available in all POSIX-like systems.

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |memchr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_six.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

int siochr_pos(cchar *sp,int sl,int sch) noex {
    	csize ssz = size_t(sl) ;
	int ri = -1 ;
	if (char *tp = charp(memchr(sp,sch,ssz))) {
	    if ((ri = intconv(tp - sp)) > 0) {
	        if (lenstrx(sp,ri) < ri) ri = -1 ;
	    }
	} /* end if (hit) */
	return ri ;
} /* end subroutine (siochr_pos) */


