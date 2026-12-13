/* hdbstr_getval SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* get a value given a key */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-09-10, David A­D­ Morano
	This subroutine was originally written for Rightcore Network
	Services (RNS).

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	hdbstr_getval

	Description:
	This subroutine will retreive (get) a value given a key.

	Synopsis:
	int hdbstr_getval(hdbstr *op,cchar *kp,int kl,cchar **rpp) noex

	Arguments:
	op		object pointer
	kp		key string pointer
	kl		key string length
	rpp		result pointer pointer

	Returns:
	>=0		length of value
	<0		error (system-return)

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD |UCHAR_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */

#include	"hdbstr.h"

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

int hdbstr_getval(hdbstr *op,ccharp kp,int kl,ccharpp rpp) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	int		rl = 0 ; /* return-value */
	if (op && kp) ylikely {
	    if (kl < 0) kl = lenstr(kp) ;
	    if (hdb_cur cur ; (rs = hdb_curbeg(op,&cur)) >= 0) {
		ccharp rp{} ;
	        if ((rs = hdbstr_curfetch(op,kp,kl,&cur,&rp)) >= 0) {
	            rl = lenstr(rp) ;
	            if (rpp) *rpp = rp ;
		} /* end if */
		rs1 = hdb_curend(op,&cur) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end if (hdb-curor) */
	} /* end if (non-null) */
	return (rs >= 0) ? rl : rs ;
} /* end suberoutine (hdbstr_getval) */


/* local subroutines */


