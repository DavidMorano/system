/* filerec2 SUPPORT (Module-Implementation-Unit) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* implement a map container of blocks (of a given structure) */
/* version %I% last-modified %G% */


/* revision history:

	= 2011-04-12, David A­D­ Morano
	This code was originally written.  Only the introduction
	of C++11 has allowed this (finally), due to the addition
	(in C++11) of |unordered_map(3c++)|.

*/

/* Copyright © 2011 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	filerec (File-Record)

	Description:
	This object implements a set (an un-ordered set) with a key
	consisting of device and inode numbers.

	Symopsis:
	int filerec_start(int n = 0) noex

	Arguments:
	n		suggested starting length

	Returns:
	>=0		ok
	<0		error (system-return)

*******************************************************************************/

module ;

#include	<envstandards.h>	/* ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<new>			/* CSTD */
#include	<utility>		/* C++STD |pair(3c++)| */
#include	<unordered_set>		/* C++STD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ulogerror.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

module filerec ;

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


/* local subroutines (methods) */

int filerec::curbeg(filerec_cur *curp) noex {
	int		rs = SR_NOTOPEN ;
	if (setp && curp) ylikely {
	    rs = SR_OK ;
	    curp->it = setp->begin() ;
	} /* end if (valid) */
	return rs ;
} /* end method (filerec::curbeg) */

int filerec::curend(filerec_cur *curp) noex {
	int		rs = SR_NOTOPEN ;
	if (setp && curp) ylikely {
	    rs = SR_OK ;
	    curp->it = setp->end() ;
	} /* end if (valid) */
	return rs ;
} /* end method (filerec::curend) */

int filerec::curenum(filerec_cur *curp,const filerec_ent **rpp) noex {
	int		rs = SR_FAULT ;
	if (setp && curp) ylikely {
	    stype::iterator ite = setp->end() ;
	    rs = 0 ; /* signal "not-found" */
	    if (curp->it != ite) {
		rs = 1 ; /* signal "have-somthing" */
		if (rpp) {
		    const filerec_ent &rent = *curp->it++ ;
		    *rpp = &rent ;
		}
	    } /* end if (not at end) */
	} /* end if (valid) */
	return rs ;
} /* end method (filerec::curenum) */


