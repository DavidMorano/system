/* proginfo_base7 MODULE (Module-Implementation) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* program information */
/* version %I% last-modified %G% */

#define	CF_DEBUG	1		/* debugging */

/* revision history:

	= 1998-03-17, David A­D­ Morano
	I enhanced this somewhat from my previous version.

	= 2026-10-20, David A­D­ Morano
	Modularized.

*/

/* Copyright © 1998,2026 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Module:
	proginfo_base

	Description:
	This module provides a very basic set of simple subroutines
	for basic program management.

*******************************************************************************/

module ;

#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/types.h>		/* POSIX */
#include	<sys/param.h>		/* POSIX */
#include	<unistd.h>		/* POSIX |gethostid(3c)| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD */
#include	<algorithm>		/* C++STD |min(3c++)| + |max(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ucmem.h>		/* LIBUC */
#include	<ucgetpid.h>		/* LIBUC */
#include	<getnodename.h>		/* LIBUC */
#include	<getpwd.h>		/* LIBUC */
#include	<vecstr.h>		/* LIBUC */
#include	<ids.h>			/* LIBUC */
#include	<logfile.h>		/* LIBUC */
#include	<sfx.h>			/* LIBUC */
#include	<snx.h>			/* LIBUC */
#include	<rmx.h>			/* LIBUC */
#include	<mkpathx.h>		/* LIBUC */
#include	<snwcpy.h>		/* LIBUC */
#include	<strn.h>		/* LIBUC */
#include	<strw.h>		/* LIBUC */
#include	<sncpy.h>		/* LIBUC */
#include	<matstr.h>		/* LIBUC */
#include	<hasx.h>		/* LIBUC */
#include	<xidend.hh>		/* LIBU */
#include	<vardefs.h>		/* LIBU */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */
#include	<libdebug.h>		/* LIBDEBUG |DEBUGPRINTF(3debug)| */
#include	<prognamevar.hh>	/* LIBDAM */

#include	"proginfo.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

module proginfo.base ;

import libutil ;			/* |memclear(3u)| */

/* local defines */

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif


/* imported namespaces */

using std::min ;			/* subroutine-template */
using std::max ;			/* subroutine-template */
using libuc::mem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local ccharp	char_progname	(PI *) noex ;
local ccharp	char_progename	(PI *) noex ;
local ccharp	char_progdname	(PI *) noex ;
local ccharp	char_rootdname	(PI *) noex ;


/* local variables */

statcexpr bool		f_debug = CF_DEBUG ;


/* exported variables */


/* exported subroutines */


/* local subroutines */

proginfo_ccharp::operator ccharp () noex {
    	ccharp	rp = nullptr ;
	switch (w) {
	case proginfomem_progname:
	    rp = char_progname(op) ;
	    break ;
	case proginfomem_progename:
	    rp = char_progename(op) ;
	    break ;
	case proginfomem_progdname:
	    rp = char_progdname(op) ;
	    break ;
	case proginfomem_rootdname:
	    rp = char_rootdname(op) ;
	    break ;
	} /* end switch */
	return rp ;
} /* end method (proginfo_ccharp::operator) */

local ccharp char_progname(PI *pip) noex {
    	ccharp		rp ;
	if ((rp = pip->progname.vap) == nullptr) {
	    if (int rs = proginfo_progpname(pip) ; rs >= 0) {
	        rp = pip->progname.vap ;
	        pip->prs = rs ;
	    } /* end if (proginfo_progpname) */
	} /* end if (needed) */
	return rp ;
} /* end subroutine (char_progname) */

local ccharp char_progename(PI *pip) noex {
    	ccharp		rp ;
	if ((rp = pip->progename.vap) == nullptr) {
	    if (int rs = proginfo_progename(pip) ; rs >= 0) {
	        rp = pip->progename.vap ;
	        pip->prs = rs ;
	    } /* end if (proginfo_progename) */
	} /* end if (needed) */
	return rp ;
} /* end subroutine (char_progename) */

local ccharp char_progdname(PI *pip) noex {
    	ccharp		rp ;
	if ((rp = pip->progdname.vap) == nullptr) {
	    if (int rs = proginfo_progdname(pip) ; rs >= 0) {
	        rp = pip->progdname.vap ;
	        pip->prs = rs ;
	    } /* end if (proginfo_progdname) */
	} /* end if (needed) */
	return rp ;
} /* end subroutine (char_progdname) */

local ccharp char_rootdname(PI *pip) noex {
    	ccharp		rp ;
	if ((rp = pip->rootdname.vap) == nullptr) {
	    if (int rs = pip->prs ; rs >= 0) {
	        if ((rs = proginfo_rootdname(pip)) >= 0) {
	            rp = pip->rootdname.vap ;
		    pip->pr = rp ;
	            pip->prs = rs ;
	        } /* end if (proginfo_rootdname) */
	    } /* end if (valid) */
	} /* end if (needed) */
	return rp ;
} /* end subroutine (char_rootdname) */


