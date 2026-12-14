/* proginfo_base2 MODULE (Module-Implementation) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* program information */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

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
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ascii.h>		/* LIBU */
#include	<ucmem.h>		/* LIBUC */
#include	<ucfileop.h>		/* LIBUC */
#include	<getx.h>		/* LIBUC */
#include	<getnodename.h>		/* LIBUC */
#include	<getpwd.h>		/* LIBUC */
#include	<logfile.h>		/* LIBUC */
#include	<mkpathx.h>		/* LIBUC */
#include	<pathadd.h>		/* LIBUC */
#include	<snwcpy.h>		/* LIBUC */
#include	<sncpy.h>		/* LIBUC */
#include	<strn.h>		/* LIBUC */
#include	<strw.h>		/* LIBUC */
#include	<ids.h>			/* LIBUC */
#include	<sfx.h>			/* LIBUC */
#include	<snx.h>			/* LIBUC */
#include	<rmx.h>			/* LIBUC */
#include	<hasx.h>		/* LIBUC */
#include	<isnot.h>		/* LIBUC */
#include	<vardefs.h>		/* LIBU */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */
#include	<libdebug.h>		/* LIBDEBUG |DEBUGPRINTF(3debug)| */
#include	<prognamevar.hh>	/* LIBDAM */

#include	"proginfo.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

module proginfo.base ;

import libutil ;			/* |memclear(3u)| */
import usysbasic ;			/* |uloadwd(3u)| */

/* local defines */

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif


/* imported namespaces */

using libuc::mem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    enum execnamermems {
	execnamermem_mkpwd,
	execnamermem_finish,
	execnamermem_overlast
    } ; /* end enum (execnamermems) */
    struct execnamer ;
    struct execnamer_co {
	execnamer	*op = nullptr ;
	int		w = -1 ;
	void operator () (execnamer *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	operator int () noex ;
    } ; /* end struct */
    struct execnamer {
	friend		execnamer_co ;
        execnamer_co	mkpwd ;
        execnamer_co	finish ;
	proginfo	*pip ;
	ccharp     	efn ;		/* Execytion-File-Name */
	charp		pwdbuf ;
	int		pwdlen ;
	int		pwdl ;
	operator int 	() noex ;
	int tryargz	() noex ;
	int tryshell	() noex ;
	int tryenvfn	() noex ;
	int trysys	() noex ;
	execnamer(proginfo *p) noex : pip(p), efn(nullptr) { 
	    mkpwd	(this,execnamermem_mkpwd) ;
	    finish	(this,execnamermem_finish) ;
	    pwdbuf	= nullptr ;
	    pwdlen	= 0 ;
	    pwdl	= 0 ;
	} ; /* end ctor */
	private:
	int checkstr	(ccharp) noex ;
	int checkrel	(ccharp) noex ;
	int verify	(ccharp) noex ;
	int pmkpwd	() noex ;
	int pfinish	() noex ;
    } ; /* end struct (execnamer) */
    typedef int (execnamer::*execnamer_m)() noex ;
} /* end namespace */


/* forward references */

local ccharp	getunderpath(ccharp) noex ;


/* local variables */

constexpr execnamer_m	mfuns[] = {
    	&execnamer::tryargz,
    	&execnamer::tryshell,
    	&execnamer::tryenvfn,
    	&execnamer::trysys
} ; /* end array */

statcexpr int		chx_star	= CH_STAR ;
statcexpr bool		f_debug		= CF_DEBUG ;


/* exported variables */


/* exported subroutines */

int proginfo_progename(PI *pip) noex {
    	cnullptr	np{} ;
	int		rs = SR_FAULT ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	DEBUGPRINTF("ent\n") ;
	if (pip) ylikely {
	    if ((rs = pip->prs) >= 0) ylikely {
	        if (pip->progename.vap == np) {
	            if (execnamer eo(pip) ; (rs = eo) > 0) {
			{
			    len = rs ;
		            pip->progename.vap = eo.efn ;
			    DEBUGPRINTF("efn=%s\n",eo.efn) ;
			}
			rs1 = eo.finish ;
			if (rs >= 0) rs = rs1 ;
	            } /* end if (execnamer) */
	        } /* end if (needed) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	if (rs < 0) pip->prs = rs ;
	DEBUGPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (proginfo_progename) */


/* local subroutines */

execnamer::operator int () noex {
    	int		rs = SR_OK ;
	for (cauto &m : mfuns) {
	    rs = (this->*m)() ;
	    if (rs) break ;
	} /* end for */
	return rs ;
} /* end method (execnamer::operator) */

int execnamer::verify(ccharp fn) noex {
    	int		rs = SR_OK ;
	if (fn) {
	    if (fn[0] == '/') {
		if (ustat sb ; (rs = uc_stat(fn,&sb)) >= 0) {
		    if (S_ISREG(sb.st_mode)) {
			rs = lenstr(fn) ;
	            } /* end if */
		} else if (isNotPresent(rs)) {
	            rs = SR_OK ;
		} /* end if (uc_stat) */
	    } /* end if (valid) */
	} /* end if (non-null) */
    	return rs ;
} /* end method (execnamer::verify) */

int execnamer::tryargz() noex {
    	int		rs = SR_OK ;
	DEBUGPRINTF("ent\n") ;
	if ((efn == nullptr) || (*efn == eos)) {
	    if (ccharp argz = pip->argv[0]) {
	        DEBUGPRINTF("argz=%s\n",argz) ;
		rs = checkstr(argz) ;
	    } /* end if (got from ARGZ) */
	} /* end if (needed) */
	DEBUGPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (execnamer::tryargz) */

int execnamer::tryshell() noex {
    	int		rs = SR_OK ;
	DEBUGPRINTF("ent\n") ;
	if ((efn == nullptr) || (*efn == eos)) {
	    if (cchar *varp = getourenv(pip->envv,VARUNDER)) {
		if (ccharp cp = getunderpath(varp)) ylikely {
	            DEBUGPRINTF("cp=%s\n",cp) ;
		    rs = checkstr(cp) ;
		} /* end if (getunderpath) */
	    } /* end if (getoutenv) */
	} /* end if (needed) */
	DEBUGPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (execnamer::tryshell) */

int execnamer::tryenvfn() noex {
    	int		rs = SR_OK ;
	DEBUGPRINTF("ent\n") ;
	if ((efn == nullptr) || (*efn == eos)) {
	    if (ccharp cp = getourenv(pip->envv,VAREXECFNAME) ; cp) {
	        DEBUGPRINTF("cp=%s\n",cp) ;
		rs = checkstr(cp) ;
	    } /* end if (getoutenv) */
	} /* end if (needed) */
	DEBUGPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (execnamer::tryenvfn) */

int execnamer::trysys() noex {
    	int		rs = SR_OK ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	DEBUGPRINTF("ent\n") ;
	if ((efn == nullptr) || (*efn == eos)) {
	    if (char *fbuf ; (rs = mem.mp(&fbuf)) >= 0) ylikely {
	        if ((rs = u_execname(fbuf,rs)) > 0) ylikely {
		    DEBUGPRINTF("u_execname() rs=%d\n",rs) ;
		    DEBUGPRINTF("fbuf=%s\n",fbuf) ;
		    len = rs ;
		    rs = pip->setent(&efn,fbuf,rs) ;
	        } /* end if (u_execname) */
	        rs1 = mem.free(fbuf) ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (m-a-f) */
	} /* end if (needed) */
	DEBUGPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end method (execnamer::trysys) */

int execnamer::checkstr(ccharp str) noex {
    	int		rs = SR_OK ;
	if (str[0] == '/') {
	    if ((rs = verify(str)) > 0) {
	        efn = str ;
		DEBUGPRINTF("got rs=%d efn=%s\n",rs,efn) ;
	    } /* end if (verify) */
	} else {
	    rs = checkrel(str) ;
	} /* end if (checkx) */
	return rs ;
} /* end method (execnamer::checkstr) */

int execnamer::checkrel(ccharp fn) noex {
    	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	DEBUGPRINTF("ent fn=%s\n",fn) ;
	if (fn[0] != '/') {
	    if ((rs = mkpwd) >= 0) {
		if ((rs = pathadd(pwdbuf,pwdl,fn)) > 0) {
		    if ((rs = verify(pwdbuf)) > 0) {
		        DEBUGPRINTF("verify() rs=%d\n",rs) ;
		        DEBUGPRINTF("pwdbuf=%s\n",pwdbuf) ;
		        len = rs ;
		        rs = pip->setent(&efn,pwdbuf,rs) ;
		    } /* end if (verify) */
		} /* end if (pathadd) */
	    } /* end if (mkpwd) */
	} /* end if (abs) */
	DEBUGPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? len : rs ;
} /* end method (execnamer::checkrel) */

int execnamer::pmkpwd() noex {
    	cnullptr	np{} ;
    	int		rs = SR_OK ;
	if (pwdbuf == np) {
	    if ((rs = mem.mp(&pwdbuf)) >= 0) {
		pwdlen = rs ;
		if ((rs = getpwd(pwdbuf,pwdlen)) >= 0) {
		    pwdl = rs ;
		} /* end if (getpwd) */
	    } /* end if (memory-acquire) */
	} /* end if (neeeded) */
    	return (rs >= 0) ? pwdl : rs ;
} /* end method (execnamer::pmkpwd) */

int execnamer::pfinish() noex {
	int		rs = SR_OK ;
	int		rs1 ;
	if (pwdbuf) {
	    rs1 = mem.free(pwdbuf) ;
	    if (rs >= 0) rs = rs1 ;
	    pwdbuf = nullptr ;
	    pwdlen = 0 ;
	    pwdl   = 0 ;
	} /* end if (memory-release) */
	return rs ;
} /* end method (execnamer:pfinish) */

execnamer_co::operator int () noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case execnamermem_mkpwd:
	        rs = op->pmkpwd() ;
	        break ;
	    case execnamermem_finish:
	        rs = op->pfinish() ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (execnamer_co::operator) */

local ccharp getunderpath(ccharp varp) noex  {
    	ccharp rp = nullptr ;
	if (varp) ylikely {
	    if (ccp tp = strochr(varp,chx_star)) ylikely {
		if (tp = strochr((tp + 1),chx_star) ; tp) ylikely {
		    rp = (tp + 1) ;
		} /* end if (second star) */
	    } else {
		rp = varp ;
	    } /* end if (first star) */
	} /* end if (non-null) */
    	return rp ;
} /* end subroutine (getunderpath) */


