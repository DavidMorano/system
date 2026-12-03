/* ucmem_prime SUPPORT (3uc) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* interface components for UNIX® library-3c */
/* memory allocation facility */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-05, David A­D­ Morano
	This code was originally written.

	= 2001-02-01, David A­D­ Morano
	I expanded the storage table size somewhat for larger
	programs.  We are handling larger amounts of data now-a-days!

	= 2011-04-12, David A­D­ Morano
	I made a few changes for the new decade.  Ya, time flies when
	one is coding day and night.  The changes are:

	1. I removed support for linking in the |libmalloc| debugging
	library (was supplied by some vendor).  Find other ways to
	debug if you have to.  There was not really much to that in
	the first place, so I do not think it will be largely missed.

	2. I replaced my own beloved memory usage tracking code
	with a new implementation (a new object that I just coded
	up) that uses the the C++11 hash table capability (called
	|unordered_map| in C++11 terminology).  This new organization
	provides a better "separation of concerns" between a) the
	memory allocation process per se and b) the process of
	tracking the allocated memory blocks themselves.  The prior
	behavior was not really like me.  I should have done this
	a long time ago (in keeping with my more normal behavior).

	3. I now return statistics in a new structure named
	|ucmem_stats|.  I coded this sort of thing in other
	places I have worked, but not yet here in my own code
	(below).  I generally do not have access to code that I
	create for others (proprietary copyright and all of that).
	But I tend to follow my own recollection when implementing
	certain features over and over again over some decades.

*/

/* Copyright © 1998,2001,2011 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	uc_mem{xx}

	Description:
	This is the friendly version of the standrd |malloc(3c)|
	subroutine and its various friends.  These subroutines are
	not interpositioned on the standard versions but rather have
	their own symbol names.  The main feature of these subroutines
	is to provide an optional tracking of the allocated memory
	usage.

	API:
	uc_mallset()	turns on memory tracking
	uc_malloc()	analogous to the standard |malloc(3c)|
	uc_valloc()	analogous to the standard |valloc(3c)|
	uc_calloc()	analogous to the standard |calloc(3c)|
	uc_realloc()	analogous to the standard |realloc(3c)|
	um_free()	analogous to the standard |free(3c)|
	uc_mallpresent(cvoid *a) noex
	uc_mallout(ulong *rp) noex
	uc_mallstats(ucmem_stats *statp) noex

	Notes: 
	Because these subroutines are used *everywhere* they
	really have to be MT-safe (ya, for real).  They are not by
	themselves Async-Signal-Safe, but you can do that yourself
	if you want to.  Oh, they are Fork-Safe also.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cerrno>		/* CSTD */
#include	<climits>		/* CSTD |INT_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstdint>		/* CSTD |uintptr_t| */
#include	<new>			/* C++STD |nothrow(3c++)| */
#include	<functional>		/* C++STD |mem_fn(3c++)| */
#include	<numeric>		/* C++STD |sat_mul(3c++)| */
#include	<cstdckdint>		/* C++STD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usupport.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<ucfork.h>		/* LIBUC */
#include	<ucforkat.h>		/* LIBUC */
#include	<ucatexit.h>		/* LIBUC */
#include	<bufsize.h>		/* LIBUC */
#include	<timewatch.hh>		/* LIBU */
#include	<ptm.h>			/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"ucmem.h"

#pragma		GCC dependency		"mod/libutil.ccm"
#pragma		GCC dependency		"mod/ulibvals.ccm"
#pragma		GCC dependency		"mod/addrset.ccm"

import libutil ;			/* |memclear(3u)| */
import ulibvals ;			/* |ulibval.pagesz(3u)| */
import addrset ;

/* local defines */


/* imported namespaces */

using libuc::libmems ;			/* type */
using libuc::libmem ;			/* variable */


/* local typedefs */

extern "C" {
    typedef int (libmems::*alloc_m)(int,void *) noex ;
} /* end extern (C) */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    enum submgrmems {
	submgrmem_init,
	submgrmem_fini,
	submgrmem_vars ,
	submgrmem_overlast
    } ; /* end enum (submgrmems) */
    struct submgr ;
    struct submgr_co {
	submgr		*op = nullptr ;
	int		w = -1 ;
	constexpr void operator () (submgr *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	operator int () noex ;
	int operator () () noex { 
	    return operator int () ;
	} ; /* end */
    } ; /* end struct (submgr_co) */
    typedef int (submgr::*submgr_m)(void *,int,void *) noex ;
    struct submgr {
	typedef ucmem_stats	statblock ;
	ptm		mx ;			/* object mutex */
	addrset		mt ;
	statblock	st ;
	submgr_co	init ;
	submgr_co	fini ;
	submgr_co	vars ;
	submgr_m	m ;
	aflag		fvoid ;
	aflag		finit ;
	aflag		finitdone ;
	aflag		ftrack ;
	alloc_m		almem ;
	int		pagesz ;
	int mallcount	(ulong *) noex ;
	int mallset	(int) noex ;
	int trackstart	(int) noex ;
	int trackstarter(int) noex ;
	int trackfinish	() noex ;
	int trackcall	(void *,int = 0,void * = nullptr) noex ;
	int trackmall	(int,void *) noex ;
	int trackvall	(int,void *) noex ;
	int tracrall	(void *,int,void *) noex ;
	int trackfree	(void *) noex ;
	int trackpresent(cvoid *) noex ;	/* track-present */
	int trackcurenum(ucmem_cur *,ucmem_ent *) noex ;
	int trackreg	(cvoid *,int) noex ;	/* track-register */
	int trackrel	(cvoid *) noex ;	/* track-release */
	int trackout	(ulong *) noex ;
	int mallstats	(ucmem_stats *) noex ;
	int callxalloc	(void *,int,void *) noex ;
	int callrealloc	(void *,int,void *) noex ;
	int callfree	(void *,int,void *) noex ;
	int callpresent	(void *,int,void *) noex ;
	int callcurenum	(ucmem_cur *,ucmem_ent *) noex ;
	int iinit	() noex ; 
	int ifini	() noex ;
	int pvars	() noex ;
	void forkatbefore() noex {
	    mx.lockbeg() ;
	} ; /* end */
	void forkatafter() noex {
	    mx.lockend() ;
	} ; /* end */
	constexpr submgr() noex {
	    init	(this,submgrmem_init) ;
	    fini	(this,submgrmem_fini) ;
	} ; /* end */
	destruct submgr() noex {
	    if (cint rs = fini ; rs < 0) {
		ulogerror("ucmenalloc",rs,"dtor-fini") ;
	    } /* end */
	} ; /* end dtor */
	void rserr(int rs) noex {
	    if ((rs < 0) && (st.err_rs == 0)) {
		st.err_rs = rs ;
	    } /* end */
	} ; /* end */
	void numoutmax() noex {
	    ulong 	out = (st.num_allocs - st.num_frees) ;
	    if (out > st.num_outmax) st.num_outmax = out ;
	} ; /* end */
    } ; /* end structure (ucmem) */
} /* end namespace */

extern "C" {
    int		ucmem_init() noex ;
    int		ucmem_fini() noex ;
} /* end extern (C) */

extern "C" {
    local void	submgr_forkatbefore() noex ;
    local void	submgr_forkatafter() noex ;
    local void	submgr_exit() noex ;
} /* end extern (C) */


/* forward references */


/* local variables */

static submgr		submgr_data ;


/* exported variables */

namespace libuc {
    libuc::mems		mem ;
} /* end namespace (libuc) */

using libuc::mem ;


/* exported subroutines */

int ucmem_init() noex {
	return submgr_data.init ;
} /* end subroutine */

int ucmem_fini() noex {
	return submgr_data.fini ;
} /* end subroutine */

int uc_mallset(int cmd) noex {
    	return mem.mallset(cmd) ;
} /* end subroutine */

int uc_malloc(int sz,void *vp) noex {
    	return mem.mall(sz,vp) ;
} /* end subroutine */

int uc_valloc(int sz,void *vp) noex {
    	return mem.vall(sz,vp) ;
} /* end subroutine */

int uc_calloc(int ne,int esz,void *vp) noex {
    	return mem.call(ne,esz,vp) ;
} /* end subroutine */

int uc_realloc(void *cp,int sz,void *vp) noex {
    	return mem.rall(cp,sz,vp) ;
} /* end subroutine */

int um_free(void *vp) noex {
    	return mem.free(vp) ;
} /* end subroutine */

int uc_mallcount(ulong *rp) noex {
    	return mem.mallcount(rp) ;
} /* end subroutine */

int uc_mallpresent(cvoid *a) noex {
    	return mem.mallpresent(a) ;
} /* end subroutine */

int uc_mallout(ulong *rp) noex {
    	return mem.mallout(rp) ;
} /* end subroutine */

int uc_mallstats(ucmem_stats *statp) noex {
    	return mem.mallstats(statp) ;
} /* end subroutine */

int mem_strw(cchar *sp,int sl,cchar **rpp) noex {
    	return mem.strw(sp,sl,rpp) ;
} /* end subroutine */

int mem_mall	(int sz,void *rpp) noex {
    	return mem.mall(sz,rpp) ;
} /* end subroutine */

int mem_vall	(int sz,void *rpp) noex {
    	return mem.vall(sz,rpp) ;
} /* end subroutine */

int mem_call	(int n,int esz,void *rpp) noex {
    	return mem.call(n,esz,rpp) ;
} /* end subroutine */

int mem_rall	(void *oldp,int sz,void *rpp) noex {
    	return mem.rall(oldp,sz,rpp) ;
} /* end subroutine */

int mem_free	(void *vp) noex {
    	return mem.free(vp) ;
} /* end subroutine */

int ucmem_curbegin(ucmem_cur *curp) noex {
    	return mem.curbegin(curp) ;
} /* end subroutine */

int ucmem_curend(ucmem_cur *curp) noex {
    	return mem.curend(curp) ;
} /* end subroutine */

int ucmem_curenum(ucmem_cur *curp,ucmem_ent *rp) noex {
    	return mem.curenum(curp,rp) ;
} /* end subroutine */


/* local subroutines */

namespace libuc {
    int mems::strw(cchar *sp,int µsl,cchar **vpp) noex {
	int		rs = SR_FAULT ;
	int		ml = 0 ; /* return-value */
	if (sp && vpp) ylikely {
	    if (int sl ; (sl = getlenstr(sp,µsl)) >= 0) ylikely {
		if (char *bp ; (rs = mall((sl + 1),&bp)) >= 0) ylikely {
		    cchar **rpp = ccharpp(vpp) ;
		    ml = intconv(strcpyw(bp,sp,sl) - bp) ;
		    *rpp = bp ;
		} /* end if (memory-acquire) */
	    } /* end if (getlenstr) */
	} /* end if (non-null) */
	return (rs >= 0) ? ml : rs ;
    } /* end method (mems::strw) */
    int mems::mall(int sz,void *vpp) noex {
	submgr		*uip = &submgr_data ;
	int		rs = SR_OK ;
	int		rs1 ;
	if (uip->ftrack) {
	    rs1 = uip->trackmall(sz,vpp) ;
	    if (rs >= 0) rs = rs1 ;
	} else {
	    rs1 = libmem.mall(sz,vpp) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end */
	return (rs >= 0) ? sz : rs ;
    } /* end method (mems::mall) */
    int mems::vall(int sz,void *vpp) noex {
	submgr		*uip = &submgr_data ;
	int		rs ;
	if (uip->ftrack) {
	    rs = uip->trackvall(sz,vpp) ;
	} else {
	    rs = libmem.vall(sz,vpp) ;
	} /* end */
	return (rs >= 0) ? sz : rs ;
    } /* end method (mems::vall) */
    int mems::call(int ne,int esz,void *vpp) noex {
	int		rs = SR_TOOBIG ;
	int		sz = 0 ; /* return-value */
	if (ckd_mul(&sz,ne,esz) == false) ylikely {
	    if ((rs = mall(sz,vpp)) >= 0) ylikely {
		caddr_t	*epp = caddrp(vpp) ;
		rs = SR_BUGCHECK ;
		if (caddr_t ca = caddr_t(*epp) ; ca) ylikely {
	            rs = memclear(ca,sz) ;
		}
	    } /* end if (mem.mall) */
	} /* end if (valid) */
	return (rs >= 0) ? sz : rs ;
    } /* end method (mems::call) */
    int mems::rall(void *cp,int sz,void *vpp) noex {
	submgr		*uip = &submgr_data ;
	int		rs ;
	if (uip->ftrack) {
	    rs = uip->tracrall(cp,sz,vpp) ;
	} else {
	    rs = libmem.rall(cp,sz,vpp) ;
	} /* end */
	return (rs >= 0) ? sz : rs ;
    } /* end method (mems::rall) */
    int mems::free(void *vp) noex {
	submgr		*uip = &submgr_data ;
	int		rs = SR_OK ;
	int		rs1 ;
	if (uip->ftrack) {
	    rs1 = uip->trackfree(vp) ;
	    if (rs >= 0) rs = rs1 ;
	} else {
	    rs1 = libmem.free(vp) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if */
	return rs ;
    } /* end method (mems::free) */
    int mems::sysbuf(int w,void *vpp) noex {
	int		rs ;
	if ((rs = bufsizeget(w)) >= 0) {
	    rs = mall((rs + 1),vpp) ;
	} /* end if (bufsizeget) */
	return rs ;
    } ; /* end method (mems::sysbuf) */
    int mems::ps(void *vpp) noex {
	int		rs ;
	if ((rs = submgr_data.pagesz) >= 0) {
	    rs = vall(rs,vpp) ;
	} /* end */
	return rs ;
    } /* end method (mems::ps) */
    int mems::ma(void *vpp) noex {
	return sysbuf(bufsize_ma,vpp) ;
    } ; /* end */
    int mems::ml(char **cpp) noex {
	return sysbuf(bufsize_ml,cpp) ;
    } ; /* end */
    int mems::mn(char **cpp) noex {
	return sysbuf(bufsize_mn,cpp) ;
    } ; /* end */
    int mems::mp(char **cpp) noex {
	return sysbuf(bufsize_mp,cpp) ;
    } ; /* end */
    int mems::nn(char **cpp) noex {
	return sysbuf(bufsize_nn,cpp) ;
    } ; /* end */
    int mems::un(char **cpp) noex {
	return sysbuf(bufsize_un,cpp) ;
    } ; /* end */
    int mems::gn(char **cpp) noex {
	return sysbuf(bufsize_gn,cpp) ;
    } ; /* end */
    int mems::pn(char **cpp) noex {
	return sysbuf(bufsize_pn,cpp) ;
    } ; /* end */
    int mems::protname(char **cpp) noex {
	return sysbuf(bufsize_protname,cpp) ;
    } ; /* end */
    int mems::netwname(char **cpp) noex {
	return sysbuf(bufsize_netwname,cpp) ;
    } ; /* end */
    int mems::hostname(char **cpp) noex {
	return sysbuf(bufsize_hostname,cpp) ;
    } ; /* end */
    int mems::servname(char **cpp) noex {
	return sysbuf(bufsize_servname,cpp) ;
    } ; /* end */
    int mems::ut(void *vpp) noex {
	return sysbuf(bufsize_ut,vpp) ;
    } ; /* end */
    int mems::pw(void *vpp) noex {
	return sysbuf(bufsize_pw,vpp) ;
    } ; /* end */
    int mems::sp(void *vpp) noex {
	return sysbuf(bufsize_sp,vpp) ;
    } ; /* end */
    int mems::ua(void *vpp) noex {
	return sysbuf(bufsize_ua,vpp) ;
    } ; /* end */
    int mems::gr(void *vpp) noex {
	return sysbuf(bufsize_gr,vpp) ;
    } ; /* end */
    int mems::pj(void *vpp) noex {
	return sysbuf(bufsize_pj,vpp) ;
    } ; /* end */
    int mems::pr(void *vpp) noex {
	return sysbuf(bufsize_pr,vpp) ;
    } ; /* end */
    int mems::nw(void *vpp) noex {
	return sysbuf(bufsize_nw,vpp) ;
    } ; /* end */
    int mems::ho(void *vpp) noex {
	return sysbuf(bufsize_ho,vpp) ;
    } ; /* end */
    int mems::sv(void *vpp) noex {
	return sysbuf(bufsize_sv,vpp) ;
    } ; /* end */
    int mems::fs(char **cpp) noex {
	return sysbuf(bufsize_fs,cpp) ;
    } ; /* end */
    int mems::sn(char **cpp) noex {
	return sysbuf(bufsize_sn,cpp) ;
    } ; /* end */
    int mems::zn(char **cpp) noex {
	return sysbuf(bufsize_zn,cpp) ;
    } ; /* end */
    int mems::zi(char **cpp) noex {
	return sysbuf(bufsize_zi,cpp) ;
    } ; /* end */
    int mems::ad(char **cpp) noex {
	return sysbuf(bufsize_mailaddr,cpp) ;
    } ; /* end */
    int mems::mailaddr(char **cpp) noex {
	return sysbuf(bufsize_mailaddr,cpp) ;
    } ; /* end */
    int mems::mallset(int cmd) noex {
	return submgr_data.mallset(cmd) ;
    } /* end method (mems::mallset) */
    int mems::mallcount(ulong *rp) noex {
	return submgr_data.mallcount(rp) ;
    } /* end method (mems::mallcount) */
    int mems::mallout(ulong *rp) noex {
	return submgr_data.trackout(rp) ;
    } /* end method (mems::mallout) */
    int mems::mallstats(ucmem_stats *statp) noex {
	int		rs = SR_FAULT ;
	if (statp) {
	    rs = submgr_data.mallstats(statp) ;
	} /* end if (non-null) */
	return rs ;
    } /* end method (mems::_mallstats) */
    int mems::mallpresent(cvoid *a) noex {
	return submgr_data.trackpresent(a) ;
    } /* end method (mems::mallpresent) */
    int mems::curbegin(ucmem_cur *curp) noex {
    	cnothrow	nt{} ;
	int		rs = SR_FAULT ;
	if (curp) ylikely {
	    rs = SR_NOMEM ;
	    if (addrset_cur *acp = new(nt) addrset_cur ; acp) ylikely {
	        addrset		*aop = &submgr_data.mt ;
		if ((rs = aop->curbegin(acp)) >= 0) ylikely {
		   curp->mcp = acp ;
		} /* end if */
		if (rs < 0) {
		    delete acp ;
		} /* end if (error) */
	    } /* end if (new-addrset_cur) */
	} /* end if (non-null) */
	return rs ;
    } /* end method (mems::curbegin) */
    int mems::curend(ucmem_cur *curp) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (curp) ylikely {
	    rs = SR_OK ;
	    if (curp->mcp) ylikely {
	        addrset		*aop = &submgr_data.mt ;
	        addrset_cur	*acp = (addrset_cur *) curp->mcp ;
		{
		    rs1 = aop->curend(acp) ;
		    if (rs >= 0) rs = rs1 ;
		} /* end */
		{
		    delete acp ;
		} /* end */
		curp->mcp = nullptr ;
	    } /* end if */
	} /* end if (non-null) */
	return rs ;
    } /* end method (mems::curend) */
    int mems::curenum(ucmem_cur *curp,ucmem_ent *rp) noex {
	int		rs = SR_FAULT ;
	if (curp && rp) {
	    rs = submgr_data.trackcurenum(curp,rp) ;
	} /* end if (non-null) */
	return rs ;
    } /* end method (mems::curenum) */
} /* end namespace */

int submgr::pvars() noex {
    	int		rs ;
	if (static cint rsp = ulibval.pagesz ; (rs = rsp) >= 0) {
	    pagesz = rsp ;
	} /* end if (ulibval) */
    	return rs ;
} /* end method (submgr::pvars) */

int submgr::iinit() noex {
	int		rs = SR_NXIO ;
	int		f = false ;
	if (! fvoid) ylikely {
	    cint	to = utimeout[uto_busy] ;
	    rs = SR_OK ;
	    if (! finit.testandset) {		/* <- the money shot */
	        if ((rs = mx.create) >= 0) {
	            void_f	b = submgr_forkatbefore ;
	            void_f	a = submgr_forkatafter ;
	            if ((rs = uc_forkatrec(b,a,a)) >= 0) {
			void_f	e = submgr_exit ;
	                if ((rs = uc_atexit(e)) >= 0) {
			    if ((rs = vars) >= 0) {
	                        finitdone = true ;
	                        f = true ;
			    } /* end if (vars) */
	                } /* end if (uc_atexit) */
	                if (rs < 0) {
	                    uc_forkatexp(b,a,a) ;
			} /* end if (error) */
	            } /* end if (uc_forkat) */
	            if (rs < 0) {
	                mx.destroy() ;
		    } /* end if (error) */
	        } /* end if (ptm-create) */
	        if (rs < 0) {
	            finit = false ;
		} /* end if (error) */
	    } else if (! finitdone) {
	        timewatch	tw(to) ;
	        cauto lamb = [this] () -> int {
	            int		rsl = SR_OK ;
	            if (!finit) {
		        rsl = SR_LOCKFAIL ;		/* <- failure */
	            } else if (finitdone) {
		        rsl = 1 ;			/* <- OK ready */
	            }
	            return rsl ;
	        } ; /* end lambda (lamb) */
	        rs = tw(lamb) ;		/* <- time-watching occurs in there */
	    } /* end if (initialization) */
	} /* end if (not voided) */
	return (rs >= 0) ? f : rs ;
} /* end method (submgr::iinit) */

int submgr::ifini() noex {
	int		rs = SR_OK ;
	int		rs1 ;
	if (finitdone && (! fvoid.testandset)) {
	    if (ftrack) {
	        rs1 = trackfinish() ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    {
	        void_f	b = submgr_forkatbefore ;
	        void_f	a = submgr_forkatafter ;
	        rs1 = uc_forkatexp(b,a,a) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    {
	        rs1 = mx.destroy() ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    finit = false ;
	    finitdone = false ;
	} /* end if (initialization done) */
	return rs ;
} /* end method (submgr::ifini) */

int submgr::mallcount(ulong *rp) noex {
	const ulong	out = (st.num_allocs = st.num_frees) ;
	if (rp) ylikely {
	    *rp = out ;
	} /* end */
	return intsat(out) ;
} /* end subroutine (submgr::mallcount) */

int submgr::mallset(int cmd) noex {
	int		rs ;
	if ((rs = init) >= 0) ylikely {
	    switch (cmd) {
	    case ucmallset_off:
	        rs = trackfinish() ;
	        break ;
	    case ucmallset_on:
	        rs = trackstart(cmd) ;
	        break ;
	    default:
	        rs = SR_NOTSUP ;
	        break ;
	    } /* end switch */
	} /* end if (init) */
	return rs ;
} /* end method (submgr::mallset) */

int submgr::trackstart(int opts) noex {
	int		rs = SR_INPROGRESS ;
	int		rs1 ;
	int		rv = 0 ;
	if (! ftrack) ylikely {
	    if ((rs = mx.lockbeg) >= 0) ylikely {
	        {
	            rs = trackstarter(opts) ;
		    rv = rs ;
	        }
	        rs1 = mx.lockend ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (mutex) */
	} /* end if (was not previously tracking) */
	return (rs >= 0) ? rv : rs ;
} /* end method (submgr::trackstart) */

int submgr::trackstarter(int) noex {
	int		rs = SR_OK ;
	if ((st.err_rs >= 0) && (! ftrack)) {
	    rs = mt.start() ;
	    rserr(rs) ;
	} /* end if */
	return rs ;
} /* end method (submgr_trackstarter) */

int submgr::trackfinish() noex {
	int		rs = SR_NOTOPEN ;
	int		rs1 ;
	if (ftrack) ylikely {
	    if ((rs = mx.lockbeg) >= 0) ylikely {
		{
	            ftrack = false ;
		    rs1 = mt.finish ;
		    if (rs >= 0) rs = rs1 ;
	        }
	        rs1 = mx.lockend ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (mutex) */
	} /* end if (was tracking) */
	return rs ;
} /* end method (submgr::trackfinish) */

int submgr::trackcall(void *cp,int sz,void *vp) noex {
	int		rs ;
	int		rs1 ;
	int		rv = 0 ;
	if ((rs = init) >= 0) ylikely {
	    if ((rs = uc_forklockbeg(-1)) >= 0) ylikely {
		if ((rs = mx.lockbeg) >= 0) ylikely {
		    {
		        rs = (this->*m)(cp,sz,vp) ;
			rv = rs ;
		    }
		    rs1 = mx.lockend ;
		    if (rs >= 0) rs = rs1 ;
		} /* end if (mutex) */
		rs1 = uc_forklockend() ;
		if (rs >= 0) rs = rs1 ;
	    } /* end if (forklock) */
	} /* end if (init) */
	return (rs >= 0) ? rv : rs ;
} /* end method (submgr::trackcall) */

int submgr::trackmall(int sz,void *vp) noex {
	m = &submgr::callxalloc ;
	almem = &libmems::mall ;
	return trackcall(nullptr,sz,vp) ;
} /* end method */

int submgr::trackvall(int sz,void *vp) noex {
	m = &submgr::callxalloc ;
	almem = &libmems::vall ;
	return trackcall(nullptr,sz,vp) ;
} /* end method */

int submgr::tracrall(void *cp,int sz,void *vp) noex {
	m = &submgr::callrealloc ;
	return trackcall(cp,sz,vp) ;
} /* end method */

int submgr::trackfree(void *cp) noex {
	m = &submgr::callfree ;
	return trackcall(cp) ;
} /* end method */

/* track-present (address-size) */
int submgr::trackpresent(cvoid *cp) noex {
    	void	*vp = cast_const<voidp>(cp) ;
	m = &submgr::callpresent ;
	return trackcall(vp) ;
} /* end method (submgr::trackpresent) */

int submgr::trackcurenum(ucmem_cur *curp,ucmem_ent *rp) noex {
	int		rs ;
	int		rs1 ;
	int		rsz = 0 ;
	if ((rs = init) >= 0) ylikely {
	    if ((rs = uc_forklockbeg(-1)) >= 0) ylikely {
	        if ((rs = mx.lockbeg) >= 0) ylikely {
		    {
			rs = callcurenum(curp,rp) ;
			rsz = rs ;
		    }
	            rs1 = mx.lockend ;
	            if (rs >= 0) rs = rs1 ;
	        } /* end if (mutex) */
	        rs1 = uc_forklockend() ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (forklock) */
	} /* end if (init) */
	return (rs >= 0) ? rsz : rs ;
} /* end method (submgr::trackcurenum) */

int submgr::callxalloc(void *,int sz,void *vp) noex {
	int		rs ;
	int		rv = 0 ;
	if ((rs = submgr_data.pagesz) >= 0) ylikely {
	    const uintptr_t	ps = uintptr_t(rs) ;
	    const uintptr_t	ma = uintptr_t(vp) ;
	    rs = SR_BADFMT ;
	    if (ma >= ps) {		/* <- page-zero check */
	        if ((rs = (libmem.*almem)(sz,vp)) >= 0) {
		    const caddr_t a = *((caddr_t *) vp) ;
		    rv = rs ;
		    rs = trackreg(a,sz) ;
		} /* end if (memory-acquire) */
	    } /* end if (ok) */
	} /* end if (pagesz) */
	return (rs >= 0) ? rv : rs ;
} /* end method (submgr::trackmall) */

int submgr::callrealloc(void *cp,int sz,void *vp) noex {
	int		rs ;
	int		rs1 ;
	int		rv = 0 ;
	if ((rs = trackrel(cp)) >= 0) ylikely {
	    if ((rs = libmem.rall(cp,sz,vp)) >= 0) ylikely {
	        caddr_t	a = *((caddr_t *) vp) ;
	        rv = rs ;
	        {
		    rs1 = trackreg(a,sz) ;
		    if (rs >= 0) rs = rs1 ;
	        }
	    } /* end if (librealloc) */
	} /* end if (trackrel) */
	return (rs >= 0) ? rv : rs ;
} /* end method (submgr::callrealloc) */

int submgr::callfree(void *cp,int,void *) noex {
	int		rs ;
	int		rs1 ;
	int		rv = 0 ; /* return-value */
	if ((rs = trackrel(cp)) >= 0) ylikely {
	    rs1 = libmem.free(cp) ;
	    if (rs >= 0) rs = rs1 ;
	    rv = rs1 ;
	} /* end if */
	return (rs >= 0) ? rv : rs ;
} /* end method (submgr::callfree) */

/* track-present (address-size) */
int submgr::callpresent(void *cp,int,void *) noex {
	int		rs = SR_NOTOPEN ;
	int		sz = 0 ;
	if (ftrack) {
	    rs = mt.present(cp) ;
	    sz = rs ;
	} /* end */
	return (rs >= 0) ? sz : rs ;
} /* end method (submgr::callpresent) */

int submgr::callcurenum(ucmem_cur *curp,ucmem_ent *rp) noex {
	int		rs = SR_NOTOPEN ;
	int		rsz = 0 ;
	if (ftrack) {
	    addrset	*aop = &mt ;
	    addrset_cur	*acp = (addrset_cur *) curp->mcp ;
	    if (addrset_ent e{} ; (rs = aop->curenum(acp,&e)) >= 0) {
	        rp->addr = caddr_t(e.addr) ;
	        rp->asize = e.asize ;
	        rsz = intsat(e.asize) ;
	    } /* end if */
	} /* end if (tracking) */
	return (rs >= 0) ? rsz : rs ;
} /* end method (submgr::callcurenum) */

/* track-register (address-size) */
int submgr::trackreg(cvoid *a,int sz) noex {
	int		rs = SR_OK ;
	if (ftrack) {
	    rs = mt.ins(a,sz) ;
	} /* end if */
	return rs ;
} /* end method (submgr::trackreg) */

/* track-release (address-size) */
int submgr::trackrel(cvoid *a) noex {
	int		rs = SR_OK ;
	if (ftrack) {
	    rs = mt.rem(a) ;
	} /* end if */
	return rs ;
} /* end method (submgr::trackrel) */

int submgr::trackout(ulong *rp) noex {
	if (rp) {
	    *rp = st.out_size ;
	} /* end */
	return intsat(st.out_size) ;
} /* end method (submgr::trackout) */

int submgr::mallstats(ucmem_stats *statp) noex {
	int		rs ;
	int		rs1 ;
	int		rv = 0 ;
	if ((rs = init) >= 0) ylikely {
	    if ((rs = uc_forklockbeg(-1)) >= 0) ylikely {
	        if ((rs = mx.lockbeg) >= 0) ylikely {
		    {
		        *statp = st ;
	    	        rv = intsat(st.out_size) ;
		    }
	            rs1 = mx.lockend ;
	            if (rs >= 0) rs = rs1 ;
	        } /* end if (mutex) */
	        rs1 = uc_forklockend() ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (forklock) */
	} /* end if (init) */
	return (rs >= 0) ? rv : rs ;
} /* end method (submgr::mallstats) */

local void submgr_forkatbefore() noex {
	submgr_data.forkatbefore() ;
} /* end subroutine (submgr_forkatbefore) */

local void submgr_forkatafter() noex {
	submgr_data.forkatafter() ;
} /* end subroutine (submgr_forkatafter) */

local void submgr_exit() noex {
	/* submgr_data.fvoid = true ; */
} /* end subroutine (submgr_forkatafter) */

submgr_co::operator int () noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case submgrmem_init:
	        rs = op->iinit() ;
	        break ;
	    case submgrmem_fini:
	        rs = op->ifini() ;
	        break ;
	    case submgrmem_vars:
	        rs = op->pvars() ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (submgr_co::operator) */


