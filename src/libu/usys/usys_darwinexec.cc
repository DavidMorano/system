/* usys_darwinexec SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* retrieve the full path of the current process executable file */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */
#define	CF_PR		1		/* use environment program-root */
#define	CF_PATH		1		/* use environment PATH */
#define	CF_TOOLONG	0		/* ignore NAME-TOO-LONG error */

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
	darwin_execname

	Description:
	This subroutine retrieves (or tries to) the full path-name
	of the executable file of the current process.

	Synopsis:
	int darwin_execname(char *rbuf,int rlen) noex

	Arguments:
	rbuf		result buffer pointer
	rlen		result buffer length

	Returns:
	>0		exec-file found and this is its length in result buffer
	==0		exec-file not found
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

/* USYS_DARWINEXEC start */
#if	defined(OSNAME_Darwin) && (OSNAME_Darwin > 0)
#if	(! defined(SYSHAS_GETEXECNAME)) || (SYSHAS_GETEXECNAME == 0)

#include	<sys/types.h>		/* system types */
#include	<unistd.h>		/* POSIX® |getpid(2)| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* |getenv(3c)| + |getprogname(3c)| */
#include	<cstring>		/* CSTD |strchr(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usysrets.h>		/* LIBU */
#include	<usupport.h>		/* LIBU |libu::sncpy(3u)| */
#include	<localmisc.h>		/* LIBU */
#include	<dprint.hh>		/* LIBU |DPRINTF(3u)| */

#include	"usys_strxchr.h"	/* |strochr(3usys)| */
#include	"usys_isnot.hh"		/* |isnotpresent(3usys)| */
#include	"usys_pathpid.h"	/* |usys_pathpid(3usys)| */
#include	"usys_strx.h"		/* |strcpyw(3usys)| */
#include	"usys_snx.hh"		/* |sncpy(3usys)| */
#include	"usys_darwin.h"
#include	"usys_darwinpath.hh"	/* |darwin_execpath(3usys)| */
#include	"usys_darwinexec.hh"

#if	defined(SYSHAS_LIBPROC) && (SYSHAS_LIBPROC > 0)
#define	F_LIBPROC	1		/* if you have |libproc| available */
#else
#define	F_LIBPROC	0		/* no |libproc| is available */
#endif

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif
#ifndef	CF_PR
#define	CF_PR		1		/* use environment program-root */
#endif
#ifndef	CF_PATH
#define	CF_PATH		1		/* use environment PATH */
#endif
#ifndef	CF_TOOLONG
#define	CF_TOOLONG	0		/* ignore NAME-TOO-LONG error */
#endif

#define	VARUNDER	"_"
#define	VARPR		"PR"
#define	VARPATH		"PATH"
#define	MAXPATH		(4 * 1024)

import libutil ;			/* |lenstr(3u)| */
import umisc ;				/* |mknpath(3u)| */
import usysbasic ;			/* |uloadwd(3u)| */

using usys::isnotpresent ;		/* subroutine */
using usys::isnotprocess ;		/* subroutine */
using usys::sncpy ;			/* subroutine */
using usys::usys_pathpid ;		/* subroutine */
using usys::darwin_argzget ;		/* subroutine */
using usys::darwin_execpath ;		/* subroutine */

cbool		f_libproc	= bool(F_LIBPROC) ;
cbool		f_debug		= bool(CF_DEBUG) ;
cbool		f_pr		= bool(CF_PR) ;
cbool		f_path		= bool(CF_PATH) ;
cbool		f_toolong	= bool(CF_TOOLONG) ;

namespace {
    struct namer {
	ccharp		az ;
	charp		rbuf ;
	int		rlen ;
	namer(char *rb,int rl) noex : rbuf(rb), rlen(rl) { 
	    az = nullptr ;
	} ; /* end ctor */
	operator int 	() noex ;
	int tryabs	() noex ;
	int tryenv	() noex ;
	int trypwd	() noex ;
	int tryexec	() noex ;
	int trypid	() noex ;
	int trypr	() noex ;
	int trypath	() noex ;
    private:
	int prmk	(cc *,cc *,cc *) noex ;
	int pathmk	(cc *,int) noex ;
	int verify	(int = -1) noex ;
    } ; /* end struct (namer) */
    typedef int (namer::*namer_m)() ;
} /* end namespace */

local cchar *strunder(ccharp) noex ;

constexpr namer_m	namegets[] = {
    	&namer::tryabs,
    	&namer::tryenv,
	&namer::tryexec,
	&namer::trypwd,
	&namer::trypid,
	&namer::trypr,
	&namer::trypath
} ; /* end array */

constexpr cpcchar	bins[] = {
    "bin",
    "sbin",
    "libexec"
} ; /* end array (bins) */

namespace usys {
    sysret_t darwin_execname(char *obuf,int olen) noex {
	int		rs = SR_FAULT ;
	DPRINTF("ent olen=%d\n",olen) ;
	if (obuf) ylikely {
	    rs = SR_INVALID ;
	    if (olen > 0) ylikely {
		namer	geto(obuf,olen) ;
		if_conex (f_debug) {
		    strsetw(obuf,'à',olen) ;
		}
		rs = geto ;
	    } /* end if (valid) */
	} /* end if (non-null) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
    } /* end subroutine (darwin_execname) */
} /* end namespace (usys) */

namer::operator int () noex {
    	int		rs ;
	DPRINTF("ent\n") ;
	if ((rs = darwin_argzget(&az)) >= 0) {
	[[maybe_unused]] int i = 0 ;
	    DPRINTF("az=%s\n",az) ;
	    for (cauto &m : namegets) {
	DPRINTF("i=%d\n",i++) ;
	        rs = (this->*m)() ;
	        if (rs) break ;
	    } /* end for */
	} /* end if (darwin_argzget) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (namer::operator) */

int namer::verify(int len) noex {
    	int		rs = SR_OK ;
	DPRINTF("ent rlen=%d\n",rlen) ;
	if (rbuf[0] == '/') {
	    if (ustat sb ; (rs = ustatfile(rbuf,&sb)) >= 0) {
	        if (S_ISREG(sb.st_mode) && (sb.st_mode & 0111)) {
		    rs = (len >= 0) ? len : lenstr(rbuf) ;
	        } else {
		    rs = SR_OK ;
	        } /* end */
	    } else if (isnotpresent(rs)) {
	        rs = SR_OK ;
	    } else {
	        DPRINTF("ustat UN rs=%d\n",rs) ;
		if_conex (f_toolong) {
	            rs = SR_OK ;
		}
	    } /* end */
	} /* end if (absolute) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (namer::verify) */

int namer::tryabs() noex {
    	int		rs = SR_OK ;
	DPRINTF("ent\n") ;
	if (az) {
	    if (az[0] == '/') {
	        if ((rs = sncpy(rbuf,rlen,az)) > 0) {
		    rs = verify(rs) ;
	        } /* end */
	    } /* end if (non-empty) */
	} /* end if (non-null) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (namer::tryabs) */

int namer::tryenv() noex {
    	int		rs = SR_OK ;
	DPRINTF("ent\n") ;
    	if (static cchar *vap = getenv(VARUNDER) ; vap) {
	    if (vap[0] == '*') {
		if (cchar *rp = strunder(vap)) {
	            if ((rs = sncpy(rbuf,rlen,rp)) > 0) {
			rs = verify(rs) ;
		    } /* end */
		} /* end */
	    } /* end if (valid) */
	} /* end if (non-null) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (namer::tryenv) */

int namer::trypwd() noex {
    	int		rs = SR_OK ;
	DPRINTF("ent az=%s\n",az) ;
	if (az[0] != '/') {
	    if ((rs = uloadwd(rbuf,rlen)) >= 0) {
		mut int	rl = rs ;
		if (cint pl = lenstr(az) ; pl <= (rlen - (rl + 1))) {
		    rbuf[rl++] = '/' ;
		    strcpyw((rbuf + rl),az,pl) ;
		    rs = verify(rl + pl) ;
		} /* end */
	    } /* end if (uloadwd) */
	} /* end if (relative path) */
	DPRINTF("ret rbuf=%s\n",rbuf) ;
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (namer::trypwd) */

int namer::tryexec() noex {
    	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	DPRINTF("ent\n") ;
	if ((rs = darwin_execpath(rbuf,rlen)) >= 0) {
	    len = rs ;
	} else if (isnotprocess(rs) || (rs == SR_NOSYS)) {
	    rs = SR_OK ;
	} /* end */
	DPRINTF("ret rbuf=%s\n",rbuf) ;
	DPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end method (namer::tryexec) */

int namer::trypid() noex {
    	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	DPRINTF("ent\n") ;
	if_constexpr (f_libproc) {
	    con pid_t pid = getpid() ;
	    if ((rs = usys_pathpid(rbuf,rlen,pid)) >= 0) {
	        len = rs ;
	    } else if (isnotprocess(rs)) {
	        rs = SR_OK ;
	    } /* end */
	} /* end if_constexpr (f_libproc) */
	DPRINTF("ret rbuf=%s\n",rbuf) ;
	DPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end method (namer::trypid) */

int namer::trypr() noex {
    	cnullptr	np{} ;
	int		rs = SR_OK ;
	DPRINTF("ent\n") ;
	if_constexpr (f_pr) {
	    if (strchr(az,'/') == np) {
	        if (static cc *vap = getenv(VARPR) ; vap) {
	            cint	am = (R_OK|X_OK) ;
	            if ((rs = udiraccess(vap,am)) >= 0) {
		        for (cauto &bin : bins) {
			    rs = prmk(vap,bin,az) ;
			    if (rs != 0) break ;
		        } /* end for */
	            } else if (isnotpresent(rs)) {
		        rs = SR_OK ;
	            } /* end */
		} /* end if (vap) */
	    } /* end if (have a bare prog-name) */
	} /* end if_constexpr (f_pr) */
	DPRINTF("ret rs=%d\n",rs) ;
    	return rs ;
} /* end method (namer::trypr) */

int namer::prmk(cc *pr,cc *bin,cc *an) noex {
	int		rs ;
	int		len = 0 ; /* return-value */
	DPRINTF("ent\n") ;
	if ((rs = mknpath(rbuf,rlen,pr,bin,an)) > 0) {
	    rs = verify(rs) ;
	    len = rs ;
	} /* end if (mknpath) */
    	return (rs >= 0) ? len : rs ;
} /* end method (namer::prmk) */

int namer::trypath() noex {
    	cnullptr	np{} ;
    	int		rs = SR_OK ;
	int		len = 0 ; /* return-path */
	DPRINTF("ent\n") ;
	if_constexpr (f_path) {
	    if (strchr(az,'/') == np) {
	        if (static cchar *vap = getenv(VARPATH) ; vap) {
		    cchar	*paths = vap ;
		    for (char *pp ; (pp = strchr(paths,'/')) != np ; ) {
			if (cint pl = intconv(pp - paths) ; pl > 0) {
			    rs = pathmk(pp,pl) ;
			    len = rs ;
			}
			paths = (pp + 1) ;
			if (rs != 0) break ;
		    } /* end for */
		    if ((rs == 0) && (len == 0) && paths[0]) {
			cint pl = lenstr(paths) ;
			rs = pathmk(paths,pl) ;
			len = rs ;
		    } /* end if (remainder) */
	        } /* end if (path) */
	    } /* end if (have a bare prog-name) */
	} /* end if_constexpr (f_path) */
	return (rs >= 0) ? len : rs ;
} /* end method (namer::trypath) */

int namer::pathmk(cc *pp,int pl) noex {
    	int		rs = SR_OK ;
	DPRINTF("ent\n") ;
	if (pl > 0) {
	    if ((rs = mknpathw(rbuf,rlen,pp,pl)) >= 0) {
		rs = verify(rs) ;
	    } /* end if (mknpathw) */
	} /* end if (non-zero positive) */
	return rs ;
} /* end method (namer::pathmk) */

local cchar *strunder(cchar *sp) noex {
    	cnullptr	np{} ;
    	cchar		*rp ; /* return-value */
	constexpr cint	sch{'*'} ;
	if ((rp = strchr(sp,sch)) != np) {
	    if (*++rp) {
		if ((rp = strchr(rp,sch)) != np) {
		    if (*++rp == eos) {
			rp = nullptr ;
		    } /* end if (error) */
		} /* end if (strchr) */
	    } else {
		rp = nullptr ;
	    } /* end */
	} /* end if (strchr) */
	return rp ;
} /* end subroutine (strunder) */

#endif /* (! defined(SYSHAS_GETEXECNAME)) || (SYSHAS_GETEXECNAME == 0) */
#endif /* defined(OSNAME_Darwin) && (OSNAME_Darwin > 0) */
/* USYS_DARWINEXEC finish */


