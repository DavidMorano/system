/* uclibmem SUPPORT (3uc) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* interface component for UNIX® library-3c */
/* memory allocation facility (for library use) */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-05, David A­D­ Morano
	This code was originally written.

	= 2018-09-26, David A-D- Morano
	I added the |lm_rsfree(3uc)| variant.  This was first
	introduced w/ |ucmem(3uc)|.  This has some real use, but
	has not caught on in any great way.  But it is now here
	in case any facility wants to use this in the future.

*/

/* Copyright © 1998,2018 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	uc_libmemallocstrw
	uc_libmemallocitem
	uc_libmemalloc
	uc_libmemvalloc
	uc_libmemcalloc
	uc_libmemrealloc
	uc_libmemfree
	uc_libmemrsfree

	Synopsis:
	int uc_libmemallocstrw(cchar *,int,cchar **) noex ;
	int uc_libmemallocitem(cvoid *,int,voidpp) noex ;
	int uc_libmemalloc(int,void *) noex ;
	int uc_libmemvalloc(int,void *) noex ;
	int uc_libmemcalloc(int,int,void *) noex ;
	int uc_libmemrealloc(void *,int,void *) noex ;
	int uc_libmemfree(void *) noex ;
	int uc_libmemrsfree(int,void *) noex ;

	Description:
	This is the low-level component of the MEMALLOC facility.
	These subroutines need to be able to be interposed upon,
	so they have to be in their own compilation (object) image.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cerrno>		/* CSTD */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstdint>		/* CSTD |uintptr_t| */
#include	<cstdckdint>		/* |ckd_mul(3c)| */
#include	<cstring>		/* CSTD |stpncpy(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<utimeout.h>		/* LIBU |uto{x}(3u)| */
#include	<bufsizeget.h>		/* LIBUC */
#include	<sysval.hh>		/* LIBUC */
#include	<errtimer.hh>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"uclibmem.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| + |getlenstr(3u)| */

/* local defines */


/* imported namespaces */


/* local typedefs */


/* external subroutines */

extern "C" {
    int lm_mallsys(int w,charpp rpp) noex ;
} /* end extern (C) */


/* external variables */


/* local structures */

namespace {
    struct mgr ;
    typedef int (mgr::*mgr_m)(int,void *) noex ;
    struct mgr {
	mgr_m		m ;
	void		*cp ;		/* constant-void-pointer */
	mgr(void *op = nullptr) noex : cp(op) { } ;
	int operator () (int,void *) noex ;
	int stdmalloc	(int,void *) noex ;
	int stdvalloc	(int,void *) noex ;
	int stdrealloc	(int,void *) noex ;
	int stdfree	(int,void *) noex ;
    } ; /* end struct (mgr) */
} /* end namespace */


/* forward references */


/* local vaiables */

local sysval		pagesz(sysval_ps) ;


/* exported variables */

namespace libuc {
    libmems		libmem ;
} /* end namespace */

using libuc::libmem ;


/* exported subroutines */

int uc_libmemallocstrw(cchar *sp,int µsl,cchar **rpp) noex {
    	return libmem.strw(sp,µsl,rpp) ;
} /* end */

int uc_libmemallocitem(cvoid *sp,int µsl,void **rpp) noex {
    	return libmem.item(sp,µsl,rpp) ;
} /* end */

int uc_libmemalloc(int sz,void *vp) noex {
    	return libmem.mall(sz,vp) ;
} /* end */

int uc_libmemvalloc(int sz,void *vp) noex {
    	return libmem.vall(sz,vp) ;
} /* end */

int uc_libmemcalloc(int ne,int esz,void *vp) noex {
    	return libmem.call(ne,esz,vp) ;
} /* end */

int uc_libmemrealloc(void *cp,int sz,void *vp) noex {
    	return libmem.rall(cp,sz,vp) ;
} /* end */

int uc_libmemfree(void *cp) noex {
    	return libmem.free(cp) ;
} /* end */

int uc_libmemrsfree(int rs,void *p) noex {
    	return libmem.rsfree(rs,p) ;
} /* end */

int lm_ma(char **rpp) noex {
	cint	w = bufsize_ma ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_mn(char **rpp) noex {
	cint	w = bufsize_mn ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_mp(char **rpp) noex {
	cint	w = bufsize_mp ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_ml(char **rpp) noex {
	cint	w = bufsize_ml ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_mm(char **rpp) noex {
	cint	w = bufsize_mm ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_nn(char **rpp) noex {
	cint	w = bufsize_nn ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_un(char **rpp) noex {
	cint	w = bufsize_un ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_gn(char **rpp) noex {
	cint	w = bufsize_gn ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_pn(char **rpp) noex {
	cint	w = bufsize_pn ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_protname(char **rpp) noex {
	cint	w = bufsize_protname ;	/* network prot-name (protocol-name) */
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_hostname(char **rpp) noex {
	cint	w = bufsize_hostname ;	/* network host-name (host-name) */
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_servname(char **rpp) noex {
	cint	w = bufsize_servname ;	/* network serv-name (service-name) */
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_pw(char **rpp) noex {
	cint	w = bufsize_pw ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_sp(char **rpp) noex {
	cint	w = bufsize_sp ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_ua(char **rpp) noex {
	cint	w = bufsize_ua ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_gr(char **rpp) noex {
	cint	w = bufsize_gr ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_pj(char **rpp) noex {
	cint	w = bufsize_pj ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_pr(char **rpp) noex {
	cint	w = bufsize_pr ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_nw(char **rpp) noex {
	cint	w = bufsize_nw ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_ho(char **rpp) noex {
	cint	w = bufsize_ho ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_sv(char **rpp) noex {
	cint	w = bufsize_sv ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_fs(char **rpp) noex {
	cint	w = bufsize_fs ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_sn(char **rpp) noex {
	cint	w = bufsize_sn ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_zn(char **rpp) noex {
	cint	w = bufsize_zn ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_zi(char **rpp) noex {
	cint	w = bufsize_zi ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_ad(char **rpp) noex {
	cint	w = bufsize_mailaddr ;
	return lm_mallsys(w,rpp) ;
} /* end */

int lm_ps(char **rpp) noex {
	int             rs ;
        if ((rs = pagesz) >= 0) ylikely {
            cint        sz = (rs + 1) ;
            rs = libmem.vall(sz,rpp) ;
        }
        return rs ;
} /* end subroutine (lm_ps) */

int lm_mallsys(int w,charpp rpp) noex {
    	int		rs ;
	if ((rs = bufsizeget(w)) >= 0) ylikely {
	    rs = libmem.mall(rs,rpp) ;
	}
	return rs ;
} /* end subroutine (ln_mallsys) */


/* local subroutines */

namespace libuc {
    int libmems::strw(cchar *sp,int µsl,cchar **rpp) noex {
	int		rs = SR_FAULT ;
	int		rl = 0 ;
	if (sp && rpp) ylikely {
	    if (int sl ; (sl = getlenstr(sp,µsl)) >= 0) ylikely {
	        if (char *bp ; (rs = mall((sl + 1),&bp)) >= 0) ylikely {
	            *rpp = bp ;
		    {
	                char *ep = stpncpy(bp,sp,sl) ;
		        *ep = '\0' ;
		        rl = intconv(ep - bp) ;
		    }
	        } else {
		    *rpp = nullptr ;
	        } /* end if (alloc) */
	    } /* end if (getlenstr) */
	} /* end if (non-null) */
	return (rs >= 0) ? rl : rs ;
    } /* end method (libmems::strw) */
    int libmems::item(cvoid *sp,int sl,void **rpp) noex {
	int		rs = SR_FAULT ;
	int		rl = 0 ;
	if (sp && rpp) ylikely {
	    rs = SR_INVALID ;
	    if (sl > 0) ylikely {
	        if (char *bp ; (rs = mall((sl + 1),&bp)) >= 0) ylikely {
	            *rpp = bp ;
		    {
	                char *ep = charp(memcopy(bp,sp,sl)) ;
		        *ep = '\0' ;
		        rl = intconv(ep - bp) ;
		    }
	        } else {
		    *rpp = nullptr ;
	        } /* end if (alloc) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? rl : rs ;
    } /* end method (libmems::item) */
    int libmems::mall(int sz,void *vpp) noex {
	mgr		lmo ;
	lmo.m = &mgr::stdmalloc ;
	return lmo(sz,vpp) ;
    } /* end method (libmems::mall) */
    int libmems::call(int ne,int esz,void *vpp) noex {
	int		rs = SR_TOOBIG ;
	int		sz = 0 ; /* return-value */
	if (ckd_mul(&sz,ne,esz) == false) {
	    if ((rs = mall(sz,vpp)) >= 0) ylikely {
		caddr_t	*epp = caddrp(vpp) ;
		rs = SR_BUGCHECK ;
		if (caddr_t ca = caddr_t(*epp) ; ca) {
	            rs = memclear(ca,sz) ;
		}
	    } /* end if (mem.mall) */
	} /* end if (valid) */
	return (rs >= 0) ? sz : rs ;
    } /* end method (libmems::call) */
    int libmems::vall(int sz,void *vpp) noex {
	mgr		lmo ;
	lmo.m = &mgr::stdvalloc ;
	return lmo(sz,vpp) ;
    } /* end method (libmems::vall) */
    int libmems::rall(void *cp,int sz,void *vpp) noex {
	int		rs = SR_FAULT ;
	if (cp) {
	    const uintptr_t	am = (szof(uintptr_t) - 1) ;
	    const uintptr_t	v = uintptr_t(cp) ;
	    rs = SR_BADFMT ;
	    if ((v & am) == 0) {
	        mgr	lmo(cp) ;
	        lmo.m = &mgr::stdrealloc ;
	        rs = lmo(sz,vpp) ;
	    } /* end if (aligned correctly) */
	} /* end if (non-null) */
	return rs ;
    } /* end method (libmems::rall) */
    int libmems::free(void *cp) noex {
	int		rs = SR_FAULT ;
	if (cp) {
	    const uintptr_t	am = (szof(uintptr_t) - 1) ;
	    const uintptr_t	v = uintptr_t(cp) ;
	    rs = SR_BADFMT ;
	    if ((v & am) == 0) {
	        mgr	lmo(cp) ;
	        lmo.m = &mgr::stdfree ;
	        rs = lmo(1,cp) ;
	    } /* end if (valid address alignment) */
	} /* end if (non-null) */
	return rs ;
    } /* end method (libmems::free) */
    int libmems::ps(char **rpp) noex {
	int             rs ;
        if ((rs = pagesz) >= 0) ylikely {
            cint        sz = (rs + 1) ;
            rs = libmem.vall(sz,rpp) ;
        }
        return rs ;
    } ; /* end method (libmems::ps) */
    int libmems::ma(char **rpp) noex {
	return lm_mallsys(bufsize_ma,rpp) ;
    } ; /* end meþhod (libmems::ma) */
    int libmems::ml(char **rpp) noex {
	return lm_mallsys(bufsize_ml,rpp) ;
    } ; /* end meþhod (libmems::ml) */
    int libmems::mn(char **rpp) noex {
	return lm_mallsys(bufsize_mn,rpp) ;
    } ; /* end meþhod (libmems::mn) */
    int libmems::mp(char **rpp) noex {
	return lm_mallsys(bufsize_mp,rpp) ;
    } ; /* end meþhod (libmems::mp) */
    int libmems::un(char **rpp) noex {
	return lm_mallsys(bufsize_un,rpp) ;
    } ; /* end meþhod (libmems::un) */
    int libmems::gn(char **rpp) noex {
	return lm_mallsys(bufsize_gn,rpp) ;
    } ; /* end meþhod (libmems::gn) */
    int libmems::pn(char **rpp) noex {
	return lm_mallsys(bufsize_pn,rpp) ;
    } ; /* end meþhod (libmems::pn) */
    int libmems::mm(char **rpp) noex {
	return lm_mallsys(bufsize_mm,rpp) ;
    } ; /* end meþhod (libmems::mm) */
    int libmems::nn(char **rpp) noex {
	return lm_mallsys(bufsize_nn,rpp) ;
    } ; /* end meþhod (libmems::nn) */
    int libmems::protname(char **rpp) noex {
	return lm_mallsys(bufsize_protname,rpp) ;
    } ; /* end meþhod (libmems::protname) */
    int libmems::hostname(char **rpp) noex {
	return lm_mallsys(bufsize_hostname,rpp) ;
    } ; /* end meþhod (libmems::hostname) */
    int libmems::servname(char **rpp) noex {
	return lm_mallsys(bufsize_servname,rpp) ;
    } ; /* end meþhod (libmems::servname) */
    int libmems::pw(char **rpp) noex {
	return lm_mallsys(bufsize_pw,rpp) ;
    } ; /* end meþhod (libmems::pw) */
    int libmems::sp(char **rpp) noex {
	return lm_mallsys(bufsize_sp,rpp) ;
    } ; /* end meþhod (libmems::sp) */
    int libmems::ua(char **rpp) noex {
	return lm_mallsys(bufsize_ua,rpp) ;
    } ; /* end meþhod (libmems::ua) */
    int libmems::gr(char **rpp) noex {
	return lm_mallsys(bufsize_gr,rpp) ;
    } ; /* end meþhod (libmems::gr) */
    int libmems::pj(char **rpp) noex {
	return lm_mallsys(bufsize_pj,rpp) ;
    } ; /* end meþhod (libmems::pj) */
    int libmems::pr(char **rpp) noex {
	return lm_mallsys(bufsize_pr,rpp) ;
    } ; /* end meþhod (libmems::pr) */
    int libmems::nw(char **rpp) noex {
	return lm_mallsys(bufsize_nw,rpp) ;
    } ; /* end meþhod (libmems::nw) */
    int libmems::ho(char **rpp) noex {
	return lm_mallsys(bufsize_ho,rpp) ;
    } ; /* end meþhod (libmems::ho) */
    int libmems::sv(char **rpp) noex {
	return lm_mallsys(bufsize_sv,rpp) ;
    } ; /* end meþhod (libmems::sv) */
    int libmems::fs(char **rpp) noex {
	return lm_mallsys(bufsize_fs,rpp) ;
    } ; /* end meþhod (libmems::fs) */
    int libmems::sn(char **rpp) noex {
	return lm_mallsys(bufsize_sn,rpp) ;
    } ; /* end meþhod (libmems::sn) */
    int libmems::zn(char **rpp) noex {
	return lm_mallsys(bufsize_zn,rpp) ;
    } ; /* end meþhod (libmems::zn) */
    int libmems::zi(char **rpp) noex {
	return lm_mallsys(bufsize_zi,rpp) ;
    } ; /* end meþhod (libmems::zi) */
    int libmems::ad(char **rpp) noex {
	cint w = bufsize_mailaddr ;
	return lm_mallsys(w,rpp) ;
    } ; /* end meþhod (libmems::nw) */
    int libmems::rsfree(int rs,void *p) noex {
	if (p) {
    	    if (cint rs1 = free(p) ; rs >= 0) {
		rs = rs1 ;
	    }
	} else {
    	    if (rs >= 0) rs = SR_FAULT ;
	}
	return rs ;
    } /* end method (libmems::rsfree) */
} /* end namespace (libuc) */

int mgr::operator () (int sz,void *vp) noex {
	errtimer	to_again	= utimeout[uto_again] ;
	errtimer	to_busy		= utimeout[uto_busy] ;
	errtimer	to_nomem	= utimeout[uto_nomem] ;
	reterr		r ;
	int     	rs = SR_FAULT ;
	if (vp) ylikely {
	    rs = SR_INVALID ;
	    if (sz > 0) ylikely {
	        repeat {
	            if ((rs = (this->*m)(sz,vp)) < 0) {
		        r(rs) ;			/* <- default causes exit */
                        switch (rs) {
                        case SR_AGAIN:
                            r = to_again(rs) ;
                            break ;
                        case SR_BUSY:
                            r = to_busy(rs) ;
                            break ;
                        case SR_NOMEM:
                            r = to_nomem(rs) ;
                            break ;
	                case SR_INTR:
		            r(false) ;
	                    break ;
			} /* end switch */
			rs = r ;
	            } /* end if (std-call) */
	        } until ((rs >= 0) || r.fexit) ;
	    } /* end if (valid size) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (mgr::operator) */

int mgr::stdmalloc(int sz,void *vp) noex {
	csize		msize = size_t(sz) ;
	int		rs ;
	void		**rpp = voidpp(vp) ;
	errno = 0 ;
	if (void *rp ; (rp = malloc(msize)) != nullptr) ylikely {
	    rs = sz ;
	    *rpp = rp ;
	} else {
	    rs = (neg errno) ;
	    *rpp = nullptr ;
	}
	return rs ;
} /* end method (mgr::stdmalloc) */

int mgr::stdvalloc(int sz,void *vp) noex {
	csize		msize = size_t(sz) ;
	int		rs ;
	void		**rpp = voidpp(vp) ;
	errno = 0 ;
	if (void *rp ; (rp = valloc(msize)) != nullptr) ylikely {
	    rs = sz ;
	    *rpp = rp ;
	} else {
	    rs = (neg errno) ;
	    *rpp = nullptr ;
	}
	return rs ;
} /* end method (mgr::stdvalloc) */

int mgr::stdrealloc(int sz,void *vp) noex {
	csize		msize = size_t(sz) ;
	void		*fvp = cast_const<voidp>(cp) ;
	void		**rpp = voidpp(vp) ;
	int		rs ;
	errno = 0 ;
	if (void *rp ; (rp = realloc(fvp,msize)) != nullptr) ylikely {
	    rs = sz ;
	    *rpp = rp ;
	} else {
	    rs = (neg errno) ;
	    *rpp = nullptr ;
	}
	return rs ;
} /* end method (mgr::stdrealloc) */

int mgr::stdfree(int,void *vp) noex {
    	free(vp) ;
    	return SR_OK ;
} /* end method (mgr::stdfree) */


