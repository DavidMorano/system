/* nchr SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* count number of a specified character in a string */
/* version %I% last-modified %G% */

#define	CF_STRNCHR	0		/* use |strnchr(3dam)| */

/* revision history:

	= 1998-10-10, David A­D­ Morano
	This subroutine was modeled from an original assembly
	language version.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	nchr

	Description:
	This subroutine counts the occurences of a specified character
	in a counted c-string.

	Synopsis:
	int nchr(cchar *sp,int sl,int sch) noex

	Arguments:
	sp	string to test
	sl	length of string to test
	sch	character to search for (and count up)

	Returns:
	-	number of occurences of the character in the string

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<strn.h>		/* LIBUC |strnchr(3uc)| */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"nchr.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;

/* local defines */

#ifndef	CF_STRNCHR
#define	CF_STRNCHR	0		/* use |strnchr(3dam)| */
#endif


/* local namespaces */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */


/* local variables */

constexpr bool		f_strnchr = CF_STRNCHR ;


/* exported variables */


/* exported subroutines */

int nchr(cchar *sp,int sl,int sch) noex {
    	cnullptr	np{} ;
	int		n = -1 ; /* return-value */
	if (sp) ylikely {
	    n = 0 ;
	    if_constexpr (f_strnchr) {
	        if (sl < 0) sl = lenstr(sp) ;
	        for (cc *tp ; (tp = strnchr(sp,sl,sch)) != np ; ) {
	            n += 1 ;
	            sl -= intconv((tp + 1) - sp) ;
	            sp = (tp + 1) ;
	        } /* end for */
	    } else {
	        while (sl-- && sp[0]) {
	           cint	ch = mkchar(sp[0]) ;
	           n += (ch == sch) ;
	           sp += 1 ;
	        } /* end while */
	    } /* end if_constexpr (f_strnchr) */
	} /* end if (non-null) */
	return n ;
} /* end subroutine (nchr) */


