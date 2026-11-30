/* getnodedomain SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* get the local node-name and INET domain-name */
/* version %I% last-modified %G% */

#define	CF_DEBUG	1		/* debugging */
#define	CF_GUESS	0		/* try to guess domain names? */

/* revision history:

	= 1998-07-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Names:
	getnodedomain
    	getinetdomain
    	getsysdomain

	Description:
	Get the local host node name and INET domain name.

	Synopsis:
	int getnodedomain	(char *nrbuf,char *drbuf) noex
    	int getinetdomain	(char *rbuf,int rlen) noex
    	int getsysdomain	(char *rbuf,int rlen) noex

	Arguments:
	nrbuf		result buffer to receive the local node name
	drbuf		result buffer to receive the local INET domain name
	rbuf		result buffer pointer
	rlen		result buffer length

	Returns:
	SR_OK		if OK
	SR_NOTFOUND	if could not get something needed for 
			correct operation

	The algorithm for finding the local nodename is:
	1. use the first component of the environment variable NODE
	2. use the first component of the nodename returned from
	the system

	NOTE: Searching for the "current" domain is not an easy
	task and never has been.  There is no easy way to find out
	the domain part of the hostname for the current machine
	node.

	We use the following algorithm for finding the local domain:

	1. use the environment variable DOMAIN

	2. use the first component of the LOCALDOMAIN environment variable

	3. see if the environment variable NODE has a domain

	4. get the node name from the system and see if it has a domain

	5. lookup the system node name with the system resolver functions
	   and grab the first name for the current node that has a domain
	   attached

	6. use the domainname given in the resolver configuration file
           (keyword 'domain') if it is not corrupted

	7. use the first component of the 'search' keyword from the
	   resolver configuration file (NOT YET IMPLEMENTED!)

	8. we try to guess what the domain name is from the given
	   node name

	9. return that we could not find a domain for the current node!

	Implemention-notes:
	1. If a node-name is **not** requested by the caller, we
	need to allocated a buffer to hold a temporary resuling
	node-name anyway.  This is needed to that when serching for
	a domain-name, if one was also requested, I can use the
	information in the stored node-name information for a
	possible domain-name.  The stored note-name information
	might contain an appended domain-name.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<fcntl.h>		/* POSIX® |O_RDONLY| */
#include	<climits>		/* CSTD |INT_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD */
#include	<algorithm>		/* C++STD |min(3c++)| + |max(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ucinfo.h>		/* LIBUC */
#include	<uclibmem.h>		/* LIBUC */
#include	<ucopen.h>		/* LIBUC */
#include	<ucdesc.h>		/* LIBUC */
#include	<ucgetx.h>		/* LIBUC */
#include	<ucgetho.h>		/* LIBUC */
#include	<bufsize.h>		/* LIBUC */
#include	<estrings.h>		/* LIBUC most all string subroutines */
#include	<filer.h>		/* LIBUC */
#include	<strn.h>		/* LIBUC */
#include	<six.h>			/* LIBUC */
#include	<sfx.h>			/* LIBUC */
#include	<sncpyx.h>		/* LIBUC */
#include	<snwcpy.h>		/* LIBUC */
#include	<strdcpyx.h>		/* LIBUC */
#include	<char.h>		/* LIBUC */
#include	<isnot.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */
#include	<deb.hh>		/* LIBU |DEBPRINTF(3u)| */

#include	"getnodedomain.h"

#pragma		GCC dependency		"mod/libutil.ccm"
#pragma		GCC dependency		"mod/uconstants.ccm"
#pragma		GCC dependency		"mod/deb.ccm"

import libutil ;			/* |memclear(3u)| + |lenstr(3u)| */
import uconstants ;			/* |varname(3u)| */
import findnode ;			/* find a user-domain */
import deb ;				/* debugging */

/* local defines */

#define	RESOLVFNAME	"/etc/resolv.conf"
#define	LOCALHOSTNAME	"localhost"

#define	DEFDOMAIN	"local"
#define	FILERLEN	1024		/* initial size for FILER */
#define	TO_READ		30		/* time-out for read */

#define	TRY		tryer

#define	ISWHT(ch)	CHAR_ISWHITE(ch)

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif
#ifndef	CF_GUESS
#define	CF_GUESS	0
#endif


/* imported namespaces */

using std::min ;			/* subroutine-template */
using std::max ;			/* subroutine-template */
using libuc::libmem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct initer {
	operator int () noex ;
    } ; /* end struct (initer) */
    struct vars {
	int		maxnodelen ;
	int		maxhostlen ;
	operator int () noex ;
    } ; /* end struct (vars) */
    struct tryer_fl {
	uint		initenvnode:1 ;
	uint		inituname:1 ;
	uint		initnode:1 ;
	uint		envnode:1 ;
	uint		uname:1 ;
	uint		node:1 ;
    } ; /* end struct (tryer_flags) */
    struct tryer_un {
	ccharp		unodename ;
	int		syslen ;
	int		reglen ;
    } ; /* end struct (tryer_un) */
    struct tryer {
	tryer_un	un ;
	char		*nrbuf ;	/* passed caller argument (returned) */
	char		*drbuf ;	/* passed caller argument (returned) */
	char		*ntbuf ;	/* allocation tracking */
	char		*utsp ;		/* buffer for |utsname(2)| */
	cchar		*vnode ;
	tryer_fl	fl ;
	int		drlen ;
	int ºenvdomain	() noex ;
	int ºenvlocdom	() noex ;
	int ºenvnode	() noex ;
	int ºuname	() noex ;
	int ºhostname	() noex ;
	int ºgethost	() noex ;
	int ºresolve	() noex ;
	int ºguess	() noex ;
	int ºhostsdom	() noex ;
	int ºdefdom	() noex ;
    } ; /* end struct (try) */
    typedef int (tryer::*tryer_m)() noex ;
    struct guess {
	cchar		*name ;
	cchar		*domain ;
    } ; /* end struct (guess) */
} /* end namespace */

typedef int (*try_f)(TRY *) noex ;


/* forward references */

local int	getnode		(TRY *,charp) noex ;
local int	getdomain	(TRY *,charp) noex ;

local int	try_start	(TRY *,char *,char *,int) noex ;
local int	try_finish	(TRY *) noex ;
local int	try_resolvefd	(TRY *,char *,int,int) noex ;
local int	try_resolvefile	(TRY *,cchar *) noex ;
local int	try_finix	(TRY *) noex ;

local int	try_envnodeinit	(TRY *) noex ;
local int	try_envnodefini	(TRY *) noex ;
local int	try_unameinit	(TRY *) noex ;
local int	try_unamefini	(TRY *) noex ;
local int	try_nodeinit	(TRY *) noex ;
local int	try_nodefini	(TRY *) noex ;
local int	try_utsinit	(TRY *) noex ;
local int	try_utsfini	(TRY *) noex ;

local con guess	*guesser	(ccharp) noex ;

local int	rmwhitedot	(char *,int) noex ;


/* local variables */

constexpr tryer_m	tryusrs[] = {
	&tryer::ºenvdomain,
	&tryer::ºenvlocdom,
	&tryer::ºenvnode,
	&tryer::ºuname,
	&tryer::ºhostname,
	&tryer::ºgethost,
	&tryer::ºresolve,
	&tryer::ºguess,
	&tryer::ºhostsdom,
	&tryer::ºdefdom
} ; /* end array */

constexpr tryer_m	trygens[] = {
	&tryer::ºuname,
	&tryer::ºhostname,
	&tryer::ºgethost,
	&tryer::ºresolve,
	&tryer::ºguess,
	&tryer::ºhostsdom,
	&tryer::ºdefdom
} ; /* end array */

constexpr cpcchar	resolvefnames[] = {
	RESOLVFNAME,			/* most operating systems */
	"/var/run/resolv.conf",		/* for example: macOS */
	nullptr
} ; /* end array */

constexpr guess		ga[] = {
	{ "rc",		"rightcore.com" },
	{ "rca",	"rightcore.com" },
	{ "rcb",	"rightcore.com" },
	{ "rcc",	"rightcore.com" },
	{ "rcd",	"rightcore.com" },
	{ "rce",	"rightcore.com" },
	{ "rcf",	"rightcore.com" },
	{ "rcg",	"rightcore.com" },
	{ "jig",	"rightcore.com" },
	{ nullptr,	nullptr }
} ; /* end array (ga) */

static initer		init ;
static vars		var ;
constexpr char		defdom[]	= DEFDOMAIN ;
constexpr bool		f_debug		= CF_DEBUG ;
constexpr bool		f_guess		= CF_GUESS ;


/* exported variables */


/* exported subroutines */

int getnodedomain(char *nrbuf,char *drbuf) noex {
	int		rs ;
	int		rs1 ;
	DEBPRINTF("ent\n") ;
	if ((rs = init) >= 0) ylikely {
	    if (TRY ti ; (rs = try_start(&ti,nrbuf,drbuf,rs)) >= 0) ylikely {
		if ((rs = getnode(&ti,nrbuf)) >= 0) {
		    rs = getdomain(&ti,drbuf) ;
		} /* end */
	        rs1 = try_finish(&ti) ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (try) */
	} /* end if (init) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (getnodedomain) */

int getsysdomain(char *drbuf,int drlen) noex {
    	cnullptr	np{} ;
	int		rs = SR_FAULT ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	if (drbuf) ylikely {
	    drbuf[0] = eos ;
	    if ((rs = init) >= 0) ylikely {
	        if (TRY ti ; (rs = try_start(&ti,np,drbuf,drlen)) >= 0) {
		    rs = SR_OK ; /* <- preparation for below */
	            for (cauto &m : trygens) {
	                rs = (ti.*m)() ;
			if (rs) break ;
	            } /* end for */
		    /* remove any stupid trailing dots if any */
	            if ((rs >= 0) && drbuf[0]) {
	                rs = rmwhitedot(drbuf,rs) ;
		        len = rs ;
	            } /* end */
	            rs1 = try_finish(&ti) ;
	            if (rs >= 0) rs = rs1 ;
	        } /* end if (try) */
	    } /* end if (init) */
	} /* end if (non-null) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (getsysdomain) */

int getinetdomain(char *drbuf,int drlen) noex {
    	cnullptr	np{} ;
	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	if (char *tbuf ; (rs = libmem.hostname(&tbuf)) >= 0) {
	    if ((rs = getnodedomain(np,tbuf)) >= 0) {
		rs = sncpy(drbuf,drlen,tbuf,rs) ;
		len = rs ;
	    } /* end if (getnodedomain) */
	    rs1 = libmem.free(tbuf) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (getsysdomain) */


/* local subroutines */

/* do we need a nodename? */
local int getnode(TRY *tip,charp nrbuf) noex {
    	int		rs = SR_OK ;
	DEBPRINTF("ent\n") ;
	if (nrbuf) {
	    DEBPRINTF("req node\n") ;
	    nrbuf[0] = eos ;
	    rs = try_nodeinit(tip) ;
	} /* end if (trying to get a nodename) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (getnode) */

/* do we need a domainname? */
local int getdomain(TRY *tip,charp drbuf) noex {
    	int		rs = SR_OK ;
	DEBPRINTF("ent\n") ;
	if (drbuf) {
	    DEBPRINTF("req domain\n") ;
	    drbuf[0] = eos ;
	    rs = SR_OK ; /* <- need for check below */
	    for (cauto &m : tryusrs) {
	        rs = (tip->*m)() ;
		if (rs) break ;
	    } /* end for */
	    /* remove any stupid trailing dots if any */
	    if ((rs >= 0) && drbuf[0]) {
	        rs = rmwhitedot(drbuf,rs) ;
	    } /* end */
	    DEBPRINTF("mid rs=%d dn=%s\n",rs,drbuf) ;
	} /* end if (trying to get a domainname) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (getdomain) */

local int try_start(TRY *tip,char *nb,char *db,int dl) noex {
	int		rs = SR_FAULT ;
	DEBPRINTF("ent\n") ;
	if (tip) ylikely {
	    int sz = 0 ;
	    memclear(tip) ;
	    if ((rs = init) >= 0) ylikely {
		cint nl = var.maxnodelen ;
		cint hl = var.maxhostlen ;
		sz += nl ;
	        tip->fl = {} ;
	        tip->un = {} ;
	        tip->nrbuf = nb ;
	        tip->drbuf = db ;
	        tip->vnode = nullptr ;
		tip->drlen = (dl >= 0) ? dl : hl ;
		DEBPRINTF("drlen=%d\n",tip->drlen) ;
	        if (nb == nullptr) {
		    int ai = 1 ;
	            if (char *bp ; (rs = lm_mall(sz,&bp)) >= 0) ylikely {
			*bp = eos ;
		        tip->ntbuf = bp + (--ai * nl) ;
			tip->nrbuf = tip->ntbuf ;
		    } /* memory-acquire) */
	        } /* end if (memory-acquire) */
	    } /* end if (init) */
	} /* end if (non-null) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (try_start) */

local int try_finish(TRY *tip) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (tip) ylikely {
	    rs = SR_OK ;
	    {
	        rs1 = try_finix(tip) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (try_finish) */

local int try_finix(TRY *tip) noex {
    	int		rs = SR_OK ;
	int		rs1 ;
	DEBPRINTF("ent\n") ;
	{
	    rs1 = try_utsfini(tip) ;
	    if (rs >= 0) rs = rs1 ;
	}
	DEBPRINTF("mid1 rs=%d\n",rs) ;
	{
	    rs1 = try_envnodefini(tip) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end */
	DEBPRINTF("mid2 rs=%d\n",rs) ;
	{
	    rs1 = try_unamefini(tip) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end */
	DEBPRINTF("mid3 rs=%d\n",rs) ;
	{
	    rs1 = try_nodefini(tip) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (try_fini) */

local int try_envnodeinit(TRY *tip) noex {
	int		rs = SR_FAULT ;
	DEBPRINTF("ent\n") ;
	if (tip) ylikely {
	    rs = SR_OK ;
	    if (! tip->fl.initenvnode) {
	        static ccharp v_node = getenver(varname.node) ;
	        tip->fl.initenvnode = true ;
		if (v_node) {
	            tip->fl.envnode = true ;
	            tip->vnode = v_node ;
		    DEBPRINTF("v_node=%s\n",v_node) ;
	        } /* end */
	    } /* end */
	} /* end if (non-null) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (try_envnodeinit) */

local int try_envnodefini(TRY *tip) noex {
    	int		rs = SR_OK ;
	tip->vnode = nullptr ;
	return rs ;
} /* end subroutine (try_envnodefini) */

local int try_unameinit(TRY *tip) noex {
	int		rs = SR_OK ;
	int		rs1 ;
	DEBPRINTF("ent\n") ;
	if (! tip->fl.inituname) {
            cint usz = szof(UTSNAME) ;
	    tip->fl.inituname = true ;
	    tip->un.syslen = -1 ;
	    tip->un.reglen = -1 ;
            if (UTSNAME *utp ; (rs = libmem.mall(usz,&utp)) >= 0) {
		if ((rs = u_uname(utp)) >= 0) {
	            ccharp	sp = utp->nodename ;
		    DEBPRINTF("nodesys=%s\n",sp) ;
	            int	sl = lenstr(utp->nodename) ;
	            if (cc *cp ; (rs = libmem.strw(sp,sl,&cp)) >= 0) {
	                tip->fl.uname = true ;
	                tip->un.unodename = cp ;
			tip->un.syslen = rs ;
		        if (int cl ; (cl = siochr(sp,sl,'.')) > 0) {
		            tip->un.reglen = cl ;
                            DEBPRINTSTR("nodereg=",cp,cl) ;
			} else {
		            tip->un.reglen = sl ;
			} /* end if (siochr) */
	            } /* end if (memory-acquire) */
	        } /* end if (u_uname) */
		rs1 = libmem.free(utp) ;
		if (rs >= 0) rs = rs1 ;
            } /* end if (m-a-f) */
	} /* end if (needed initialization) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (try_unameinit) */

local int try_unamefini(TRY *tip) noex {
    	int		rs = SR_OK ;
	int		rs1 ;
	if (tip->un.unodename) {
	    voidp vp = voidp(tip->un.unodename) ;
	    rs1 = libmem.free(vp) ;
	    if (rs >= 0) rs = rs1 ;
	    tip->un.unodename = nullptr ;
	    tip->un.syslen = 0 ;
	    tip->un.reglen = 0 ;
	} /* end if (memory-release) */
	tip->fl.uname = false ;
	return rs ;
} /* end subroutine (try_unamefini) */

local int try_nodeinit(TRY *tip) noex {
	int		rs = SR_OK ;
	DEBPRINTF("ent\n") ;
	if (! tip->fl.initnode) {
	    cint maxnode = var.maxnodelen ;
	    int		sl = -1 ;
	    ccharp	sp = nullptr ;
	    ccharp	cp ;
	    tip->fl.initnode = true ;
	    if ((rs >= 0) && (sp == nullptr)) {
		if ((rs = try_envnodeinit(tip)) >= 0) {
	            cp = tip->vnode ;
	            if (tip->fl.envnode && cp && cp[0]) {
		        sp = cp ;
		    } /* end */
		} /* end if (try_envnodeinit) */
	    } /* end if (ok) */
	    DEBPRINTF("mid1 rs=%d sp=%s\n",rs,sp) ;
	    if ((rs >= 0) && (sp == nullptr)) {
	        if ((rs = try_unameinit(tip)) >= 0) {
	            cp = tip->un.unodename ;
	            if (tip->fl.inituname && cp && cp[0]) {
			sp = cp ;
	                sl = tip->un.reglen ;
		    } /* end */
	        } /* end if (try_unameinit) */
	    } /* end if (ok) */
	    DEBPRINTF("mid2 rs=%d sp=%s\n",rs,sp) ;
	    if (rs >= 0) ylikely {
	        if (sp) {
	            if (int cl ; (cl = sfwhitedot(sp,sl,&cp)) >= 0) {
	                sp = cp ;
	                sl = cl ;
	            } /* end if (sfwhitedot) */
	            {
			ccp rp{} ;
	                tip->fl.node = true ;
	                rp = strdcpy1w(tip->nrbuf,maxnode,sp,sl) ;
	                rs = intconv(rp - tip->nrbuf) ;
	            } /* end block */
		} else {
		    rs = SR_IDRM ;
		} /* end if (error) */
	    } /* end if (ok) */
	} /* end if (initialization-needed) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? 0 : rs ;
} /* end subroutine (try_nodeinit) */

local int try_nodefini(TRY *tip) noex {
    	int		rs = SR_OK ;
	(void) tip ;
	return rs ;
} /* end subroutine (try_nodefini) */

[[maybe_unused]]
local int try_utsinit(TRY *tip) noex {
    	int		rs = SR_OK ;
	(void) tip ;
	return rs ;
} /* end subroutine (try_utsinit) */

[[maybe_unused]]
local int try_utsfini(TRY *tip) noex {
    	int		rs = SR_OK ;
	int		rs1 ;
	if (tip->utsp) {
	    rs1 = libmem.free(tip->utsp) ;
	    if (rs >= 0) rs = rs1 ;
	    tip->utsp = nullptr ;
	} /* end if (memory-release) */
	return rs ;
} /* end subroutine (try_utsfini) */

int tryer::ºenvdomain() noex {
	static cchar	*vap = getenver(varname.domain) ;
	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	DEBPRINTF("ent\n") ;
	if (vap) {
	    cchar	*cp{} ;
	    if (int cl ; (cl = sfshrink(vap,-1,&cp)) > 0) {
	        rs = snwcpy(drbuf,drlen,cp,cl) ;
		len = rs ;
	        DEBPRINTF("drbuf=%s\n",drbuf) ;
	    } /* end */
	} /* end if */
	DEBPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryer::ºenvdomain) */

int tryer::ºenvlocdom() noex {
	static cchar	*vap = getenver(varname.localdomain) ;
	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	if (vap) {
	    int		cl ;
	    cchar	*sp = vap ;
	    cchar	*cp ;
	    while (ISWHT(*sp)) {
	        sp += 1 ;
	    } /* end while */
	    cp = sp ;
	    while (*sp && (! ISWHT(*sp)) && (*sp != ':')) {
	        sp += 1 ;
	    } /* end while */
	    if ((cl = intconv(sp - cp)) > 0) {
	        rs = snwcpy(drbuf,drlen,cp,cl) ;
		len = rs ;
	    } /* end if */
	} /* end if (localdomain) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryer::ºenvlocdom) */

int tryer::ºenvnode() noex {
	int		rs ;
	int		len = 0 ; /* return-value */
	if ((rs = try_envnodeinit(this)) >= 0) {
	    if (fl.envnode) ylikely {
	        if (ccharp sp = vnode ; sp[0]) {
	            int sl = -1 ;
	            if (cchar *tp = strochr(sp,'.')) {
		        sl = intconv(tp - sp) ;
	            } /* end */
	            rs = snwcpy(drbuf,drlen,sp,sl) ;
		    len = rs ;
	        } /* end if */
	    } /* end if */
	} /* end if (try_envnodeinit) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryer::ºenvnode) */

int tryer::ºuname() noex {
	int		rs ;
	int		len = 0 ; /* return-value */
	DEBPRINTF("ent\n") ;
	if ((rs = try_unameinit(this)) >= 0) {
	    if (fl.uname) ylikely {
	        if (ccharp sp = un.unodename ; sp[0]) {
		    cint sl = lenstr(sp) ;
	            un.syslen = sl ;
	            un.reglen = sl ;
		    cchar *cp ;
	            DEBPRINTF("unode=»%s«\n",sp) ;
		    if (int cl ; (cl = sfdomain(sp,sl,&cp)) > 0) {
                        DEBPRINTSTR("udomain=",cp,cl) ;
		        un.reglen = intconv((cp - sp) - 1) ;
		        if (cmpstrn(defdom,cp,cl) != 0) {
	                    rs = sncpy(drbuf,drlen,cp,cl) ;
		            len = rs ;
		        } /* end if (cmp-not-equal) */
	            } /* end if (sfdomain) */
	        } /* end if */
	    } /* end if */
	} /* end if (try_ºunameinit) */
	DEBPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryer::ºuname) */

int tryer::ºgethost() noex {
	cnullptr	np{} ;
	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	DEBPRINTF("ent\n") ;
	if ((rs = try_nodeinit(this)) >= 0) {
	    if (fl.node) ylikely {
	        if (char *hbuf ; (rs = lm_ho(&hbuf)) >= 0) ylikely {
	            cint	hlen = rs ;
	            cchar	*nn = nrbuf ;
		    if (ucentho he ; (rs = he.getnam(hbuf,hlen,nn)) >= 0) {
	                cchar	*tp{} ; /* used-multiple */
		        bool	f = true ;
		        rs = 0 ; /* <- set-up */
	                f = f && (he.h_name != np) ;
		        f = f && ((tp = strochr(he.h_name,'.')) != np) ;
		        if (f && tp[1]) {
	                    rs = sncpy(drbuf,drlen,(tp + 1)) ;
			    len = rs ;
	                } /* end if (official name) */
	                if ((rs == 0) && he.h_aliases) ylikely {
	                    for (int i = 0 ; he.h_aliases[i] ; i += 1) {
			        cchar	*ap = he.h_aliases[i] ;
	                        if (((tp = strochr(ap,'.')) != np) && tp[1]) {
	                            rs = sncpy(drbuf,drlen,(tp+1)) ;
				    len = rs ;
	                        } /* end if */
			        if (rs != 0) break ;
	                    } /* end for */
	                } /* end if (alias names) */
	            } else if (isNotPresent(rs)) {
	                rs = SR_OK ;
	            } /* end if */
		    rs1 = lm_free(hbuf) ;
		    if (rs >= 0) rs = rs1 ;
	        } /* end if (m-a-f) */
	    } /* end if (have node) */
	} /* end if (envnodeinit) */
	DEBPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryer::ºgethost) */

int tryer::ºresolve() noex {
	int		rs = SR_OK ;
	for (int i = 0 ; (rs == SR_OK) && resolvefnames[i] ; i += 1) ylikely {
	    ccharp fn = resolvefnames[i] ;
	    rs = try_resolvefile(this,fn) ;
	} /* end for */
	return rs ;
} /* end subroutine (tryer::ºresolve) */

local int try_resolvefile(TRY *tip,cchar *fname) noex {
	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	if (char *lbuf ; (rs = lm_ml(&lbuf)) >= 0) ylikely {
	    cint	of = O_RDONLY ;
	    cint	llen = rs ;
	    cmode	om = 0 ;
	    if ((rs = uc_open(fname,of,om)) >= 0) ylikely {
		cint	fd = rs ;
		{
		    rs = try_resolvefd(tip,lbuf,llen,fd) ;
		    len = rs ;
		}
	        rs1 = uc_close(fd) ;
		if (rs >= 0) rs = rs1 ;
	    } else if (isNotPresent(rs)) {
	        rs = SR_OK ;
	    } /* end */
	    rs1 = lm_free(lbuf) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	return (rs >= 0) ? len : rs;
} /* end subroutine (try_resolvefile) */

local int tryreader(int,char *,int,cchar **) noex ;

local int try_resolvefd(TRY *tip,char *lbuf,int llen,int fd) noex {
	int		rs ;
	int		len = 0 ; /* return-value */
	if (cchar *dp{} ; (rs = tryreader(fd,lbuf,llen,&dp)) > 0) ylikely {
	    charp	drbuf = tip->drbuf ;
	    cint	drlen = tip->drlen ;
            if (dp) {
		len = rs ;
                rs = snwcpy(drbuf,drlen,dp,rs) ;
	    } /* end */
        } /* end if (tryreader) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (try_resolvefd) */

local int tryreader(int fd,char *lbuf,int llen,cchar **rpp) noex {
    	cint		bsz = FILERLEN ; /* buffer size */
	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	cchar		key[] = "domain" ;
        if (filer b ; (rs = b.start(fd,0z,bsz,0)) >= 0) ylikely {
	    cint	to = TO_READ ;
            while ((rs = b.readln(lbuf,llen,to)) > 0) {
                if ((len = sfkeyval(lbuf,rs,key,rpp)) > 0) break ;
            } /* end while (reading lines) */
            rs1 = b.finish ;
            if (rs >= 0) rs = rs1 ;
        } /* end if (filer) */
	if (len < 0) len = 0 ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryreader) */

int tryer::ºguess() noex {
	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	DEBPRINTF("ent\n") ;
	if_constexpr (f_guess) {
	    if ((rs = try_nodeinit(this)) >= 0) {
	        if (fl.node) {
	            ccharp nn = nrbuf ;
		    if (con guess *resp = guesser(nn)) {
	                rs = sncpy(drbuf,drlen,resp->domain) ;
		        len = rs ;
	            } /* end if */
	        } /* end if (have node) */
	    } /* end if (try_nodeinit) */
	} /* end if_constexpr (f_guess) */
	DEBPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryer::ºguess) */

int tryer::ºhostsdom() noex {
    	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	DEBPRINTF("ent\n") ;
	if (findnode noder ; (rs = noder.open) >= 0) {
	    if (nrbuf) {
		DEBPRINTF("nrbuf=%s\n",nrbuf) ;
		rs = noder.find(drbuf,drlen,nrbuf) ;
		len = rs ;
		DEBPRINTF("find() rs=%d drbuf=%s\n",rs,drbuf) ;
	    } /* end if (nrbuf) */
	    rs1 = noder.close ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (findnode) */
	DEBPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryer::ºhostsdom) */

int tryer::ºhostname() noex {
    	int		rs ;
	int		rs1 ;
	int		len = 0 ; ; /* return-value */
	DEBPRINTF("ent\n") ;
	if (char *hbuf ; (rs = lm_ho(&hbuf)) >= 0) ylikely {
	    cint hlen = rs ;
	    if ((rs = uc_gethostname(hbuf,hlen)) >= 0) {
		cchar *cp ;
		if (int cl = sfdomain(hbuf,rs,&cp) ; cl > 0) {
		    if (cmpstrn(defdom,cp,cl) != 0) {
		        rs = sncpy(drbuf,hlen,cp,cl) ;
		        len = rs ;
		    } /* end if (cmpstr) */
		} /* end if (sfdomain) */
	    } /* end if (uc_gethostname) */
	    rs1 = lm_free(hbuf) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	DEBPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (tryer::ºhostname) */

int tryer::ºdefdom() noex {
	DEBPRINTF("ent drlen=%d\n",drlen) ;
	return sncpy(drbuf,drlen,defdom) ;
} /* end subroutine (tryer::ºdefdom) */

initer::operator int () noex {
    	int		rs ;
    	if (static cint rsv = var ; (rs = rsv) >= 0) {
	    rs = var.maxhostlen ;
	} /* end if (vars) */
	return rs ;
} /* end method (initer::operator) */

vars::operator int () noex {
    	int		rs ;
	if ((rs = bufsizeget(bufsize_nn)) >= 0) {
	    maxnodelen = rs ;
	    if ((rs = bufsizeget(bufsize_hostname)) >= 0) {
	        maxhostlen = rs ;
	    } /* end if */
	} /* end if (bufsizeget) */
	return rs ;
} /* end method (vars::operator) */

local con guess *guesser(ccharp nn) noex {
    	con guess	*resp = nullptr ;
	for (int i = 0 ; ga[i].name ; i += 1) {
	    if (cmpstr(nn,ga[i].name) == 0) {
	        resp = (ga + i) ;
		break ;
	    } /* end if */
	} /* end for */
	return resp ;
} /* end subroutine (guesser) */

/* remove trailing whitespace and dots */
local int rmwhitedot(char *bp,int bl) noex {
	cauto isrm = [] (int ch) -> bool {
	    return (ch == '.') || ISWHT(ch) ;
	} ;
	while ((bl > 0) && isrm(bp[bl - 1])) {
	    bp[--bl] = eos ;
	} /* end while */
	return (bl > 0) ? bl : SR_NOTFOUND ;
} /* end subroutine (rmwhitedot) */


