/* usys_darwinpath SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* retrieve the full path of the current process executable file */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

/* revision history:

	= 1998-04-11, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

	= 2011-03-19, David A-D- Morano
	This was updated to replace preprocessor defines with
	C++11 'if_constexpr'.  You have got to love those 
	preprocessor defines.  Yes?

*/

/* Copyright © 1998,2011 David A-D- Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	darwin_execpath

	Description:
	This subroutine retrieves (or tries to) the full path-name
	of the executable file of the current process.

	Synopsis:
	int darwin_execpath(char *rbuf,int rlen) noex

	Arguments:
	rbuf		result buffer pointer
	rlen		result buffer length

	Returns:
	>0		number-bytes in result buffer
	==0		should not happen
	<0		error (system-return)

	Notes:
	1. Speed and execution efficiency under all execution paths
	is not of paramount importance.  This subroutine is likely
	only executed once in the whole program lifetime (and that
	at the start-up image-load time of the program).
	2. No surpise here (there is plenty of this everywehre),
	but I just wanted to mention that the Apple-Darwin operating
	system is especially messed up in that it is missing many
	of the features that we have come to expect from UNIX®-like
	operating systems.  OK, Darwin® is pretty much POSIX®
	compliant; but that is a very low bar now-a-days.  After
	some very extensive investigation of the Apple-Darwin source
	code, there appears to be only one semi-secret kernel
	subroutine interface that can supply the full path-name of
	the executable process, and that is the (relatively secret)
	|proc_info(2)| kernel call.  I use the undocumented
	|libproc(3c)| library to call |proc_info(2)| on my behalf
	(see the used subroutine |usys_pathpid(3usys)| below).
	3. Take a look at the amount of code below -- and the various
	subroutines called residing in other modules.  Ya, it is
	no joke how hard some things can be when there is not a
	full and rich set of interfaces that we mere mortals have
	come to use and love.
	3. This subroutine is both Thread-Safe and Fork-Safe.  This
	was easy since the subroutine is a pure-function.

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */

/* USYS_DARWINPATH start */
#if	defined(OSNAME_Darwin) && (OSNAME_Darwin > 0)

#include	<mach-o/dyld.h>		/* macOS */
#include	<sys/types.h>		/* system types */
#include	<unistd.h>		/* POSIX® |getpid(2)| */
#include	<climits>		/* CSTD */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD |getprogname(3c)| */
#include	<cstdint>		/* CSTD |uint32_t| */
#include	<algorithm>		/* C++STD |min(3c++)| + |max(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usysrets.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */
#include	<dprint.hh>		/* LIBU |DPRINTF(3u)| */

#include	"usys_strxchr.h"	/* |strochr(3usys)| */
#include	"usys_isnot.hh"		/* |isnotpresent(3usys)| */
#include	"usys_pathpid.h"	/* |usys_pathpid(3usys)| */
#include	"usys_strx.h"		/* |strcpyw(3usys)| */
#include	"usys_snx.hh"		/* |sncpy(3usys)| */
#include	"usys_darwin.h"
#include	"usys_darwinpath.hh"


#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif

#define	MAXPATH		MAX((4 * 1024),PATH_MAX)

import libutil ;			/* |lenstr(3u)| */

using std::min ;			/* subroutine */
using std::max ;			/* subroutine */
using usys::sncpy ;			/* subroutine */

cint		plen		= MAXPATH ;
cbool		f_debug		= CF_DEBUG ;

namespace usys {
    sysret_t darwin_execpath(char *rbuf,int rlen) noex {
	cnothrow	nt{} ;
	int		rs = SR_FAULT ;
	DPRINTF("ent rlen=%d\n",rlen) ;
	if (rbuf) ylikely {
	    rs = SR_INVALID ;
	    if (rlen > 0) ylikely {
		cint psz = max(plen,rlen) ;
		rs = SR_NOMEM ;
		if (char *pbuf = new(nt) char[psz + 1]) ylikely {
    	            uint32_t bufsize = uint32_t(psz) ;
    		    if (_NSGetExecutablePath(pbuf,&bufsize) == 0) {
			cint bl = conv<int>(bufsize) ;
			rs = sncpy(rbuf,rlen,pbuf,bl) ;
		    } else {
			rs = SR_OVERFLOW ;
		    } /* end if (ok) */
		    delete [] pbuf ;
		} /* end if (m-a-f) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
    } /* end subroutine (darwin_execpath) */
} /* end namespace (usys) */


#endif /* defined(OSNAME_Darwin) && (OSNAME_Darwin > 0) */
/* USYS_DARWINPATH finish */


