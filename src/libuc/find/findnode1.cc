/* findnode MODULE (implmentation) */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* find a node in the system HOSTS file and return a domain if found */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-01, David A­D­ Morano
	The subroutine was written from scratch. It is modeled after
	many other variations that I have written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	findnode

	Description:
	This subroutines just searches a list of directories for a
	specified file.

	Synopsis:
    	int findnode::open	(findnode *op,ccharp fn) noex
    	int findnode::find	(findnode *op,char *rb,int rl,ccharp nn) noex
    	int findnode::close	(findnode *op) noex

	Arguments:
	op		object pointer
	fn		optional source file-name (c-string pointer)
	rb		result buffer pointer
	rl		result buffer length
	nn		node-name (c-string) to search for

	Returns:
	>=0		file was found and this is the resulting plen
	<0		error (system-return)

*******************************************************************************/

module ;

#include	<envstandards.h>	/* must be ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ucmem.h>		/* LIBUC */
#include	<bufsizeget.h>		/* LIBUC */
#include	<strn.h>		/* LIBUC |strnchr(3uc)| */
#include	<vecstr.h>		/* LIBUC */
#include	<mkpathx.h>		/* LIBUC */
#include	<path.h>		/* LIBUC */
#include	<rmx.h>			/* LIBUC |rmslashes)3uc)| */
#include	<isnot.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */

#include	"findnode.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

module findnode ;

import libutil ;			/* |lenstr(3u)| */

/* local defines */


/* imported namespaces */

using libuc::mem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct vars {
	int		maxlinelen ;
	operator int () noex ;
    } ; /* end struct (vars) */
} /* end namespace */


/* forward references */


/* local variables */

static vars	var ;


/* exported variables */


/* exported subroutines */

int findnode::popen(ccharp fn) noex {
	int		rs = SR_FAULT ;
	if (fn) ylikely {
	    rs = SR_INVALID ;
	    if (fn[0]) ylikely {
		if (static cint rsv = var ; (rs = rsv) >= 0) {
		    rs = SR_NOSYS ;
		} /* end if (vars) */
	    } /* end if (rmslash) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (findnode::popen) */

int findnode::find(char *rbuf,int rlen,ccharp nn) noex {
    	int		rs = SR_FAULT ;
	int		len = 0 ; /* return-value */
	(void) rlen ;
	if (rbuf && nn) ylikely {
	    rs = SR_NOTOPEN ;
	    if (strp) {
		rs = SR_NOSYS ;
	    } /* end if (open) */
	} /* end if (non-null) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (findnode::find) */

int findnode::pclose() noex {
    	int		rs = SR_NOTOPEN ;
	if (strp) {
	    rs = SR_NOSYS ;
	} /* end if (open) */
	return rs ;
} /* end subroutine (findnode::pclose) */


/* local subroutines */

vars::operator int () noex {
    	int		rs ;
	if ((rs = bufsizeget(bufsize_ml)) >= 0) ylikely {
	    maxlinelen = rs ;
	} /* end */
	return rs ;
} /* end method (vars::operator) */

int findnode_st::operator () (ccharp fn) noex {
    	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case 0:
	        rs = op->popen(fn) ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
    	return rs ;
} /* end method (findnode_st::operator) */

int findnode_co::operator () (int) noex {
    	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case 0:
	        rs = op->pclose() ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
    	return rs ;
} /* end method (findnode_st::operator) */


