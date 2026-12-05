/* ucinfo SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* UNIX® information (a cache for |uname(2)| and sisters) */
/* version %I% last-modified %G% */


/* revision history:

	= 2000-02-01, David A­D­ Morano
	Originally written for Rightcore Network Services.

	= 2020-03-26, David A­D­ Morano
	I refactored the |ucinfo_auxload| subroutine below.  It
	previously used a proprietary interface to get that auxillary
	information, but now it uses a generic interface (suitable
	for most all UNIX®-like systems).

*/

/* Copyright © 2000 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	int ucinfo_name
	int ucinfo_aux

	Description:
	This module serves as a cache (of sorts) for UNIX® information
	that is related to the underlying machine and which does
	not (easily) change during program exection.  Since we are
	basically dealing with global data, we need to make the
	establishment of it multi-thread safe.  We also want fork
	safety.  Yes, we want everything, including cleanup on
	module unloading (since, yes, we could all be inside a
	loadable and unloadble module!).  For these purposes we
	employ the basic (and not so basic) means of accomplishing
	this.  See the code for our various machinations.

	Synopsis:
	int ucinfo_name(ucinfo_names *) noex
	int ucinfo_aux(ucinfo_auxs *) noex

	Q. Do these subroutines (the public ones) need to be 
	multi-thread-safe?
	A. What do you think?

	Q. Did these subroutines need to be async-signal-safe?
	A. No.  I do not think that these needed to be async-signal-safe.

	Q. Is it a "waste" to make these subroutines async-signal-safe?
	A. Yes. Probably.

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<sys/UTSNAME.h>		/* POSIX */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<new>			/* C++STD placement-new(c++) */
#include	<memory>		/* C++STD |destroy_at(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<usupport.h>		/* LIBU */
#include	<umem.hh>		/* LIBU */
#include	<sigblocker.h>		/* LIBU */
#include	<ucsysauxinfo.h>	/* LIBUC |SAI_{xx}| */
#include	<ucfork.h>		/* LIBUC */
#include	<ucforkat.h>		/* LIBUC */
#include	<ucatexit.h>		/* LIBUC */
#include	<bufsizeget.h>		/* LIBUC */
#include	<ptm.h>			/* LIBU */
#include	<timewatch.hh>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"ucinfo.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */


/* imported namespaces */

using std::destroy_at ;			/* subroutine */
using libu::umem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct auxinfo {
	char		*a = nullptr ;
	char		*architecture ;
	char		*platform ;
	char		*hwprovider ;
	char		*hwserial ;
	char		*nisdomain ;
        cint		nfields = 5 ;
	int		flen ;		/* length of fields (buffers) above */
	int start	() noex ;
	int finish	() noex ;
	int load	() noex ;
    } ; /* end struct (auxinfo) */
    struct setname {
	ucinfo_infoname	tmpname ;
	char		*strp = nullptr ;
	destruct setname() {
	    if (strp) {
	        umem.free(strp) ;
	        strp = nullptr ;
	    } /* end if (memory-release) */
	} ; /* end destruct */
    } ; /* end struct (setname) */
    struct setaux {
	ucinfo_infoaux	tmpaux ;
	char		*strp = nullptr ;
	destruct setaux() {
	    if (strp) {
	        umem.free(strp) ;
	        strp = nullptr ;
	    } /* end if (memory-release) */
	} ; /* end destruct */
    } ; /* end struct (setaux) */
    struct ucinfo_alloc {
	char		*name ;	/* string allocation for "name" */
	char		*aux ;	/* string allocation for "aux" */
    } ; /* end struct (ucinfo_alloc) */
    struct ucinfo {
	ptm		mx ;		/* data mutex */
	ucinfo_alloc	ao ;		/* memory allocations */
	ucinfo_infoname	name ;
	ucinfo_infoaux	aux ;
	aflag		fvoid ;
	aflag		finit ;
	aflag		finitdone ;
	int init() noex ;
	int fini() noex ;
	int getname(ucinfo_infoname *) noex ;
	int getname_setup() noex ;
	int getname_load(setname *) noex ;
	int getname_install(setname *) noex ;
	int getaux(ucinfo_infoaux *) noex ;
	int getaux_setup() noex ;
	int getaux_load(setaux *) noex ;
	int getaux_install(setaux *) noex ;
	void forkatbefore() noex {
	    mx.lockbeg() ;
	} ; /* end */
	void forkatafter() noex {
	    mx.lockend() ;
	} ; /* end */
	destruct ucinfo() noex {
	    if (cint rs = fini() ; rs < 0) {
	        ulogerror("ucinfo",rs,"dtor-fini") ;
	    } /* end */
	} ; /* end destruct (ucinfo) */
    } ; /* end struct (ucinfo) */
} /* end namespace */


/* forward references */

extern "C" {
    local void	ucinfo_forkatbefore() noex ;
    local void	ucinfo_forkatafter() noex ;
    local void	ucinfo_exit() noex ;
} /* end extern (C) */


/* local variables */

static ucinfo		ucinfo_data ;

constexpr int		sais[] = {
	SAI_ARCHITECTURE,
	SAI_PLATFORM,
	SAI_HWPROVIDER,
	SAI_HWSERIAL,
	SAI_RPCDOMAIN
} ; /* end array (sais) */


/* exported variables */


/* exported subroutines */

int ucinfo_init() noex {
	return ucinfo_data.init() ;
} /* end subroutine */

int ucinfo_fini() noex {
	return ucinfo_data.fini() ;
} /* end subroutine */

int ucinfo_name(ucinfo_infoname *unp) noex {
	return ucinfo_data.getname(unp) ;
} /* end subroutine */

int ucinfo_aux(ucinfo_infoaux *uxp) noex {
	return ucinfo_data.getaux(uxp) ;
} /* end subroutine */


/* local subroutines */

int ucinfo::init() noex {
	int		rs = SR_NXIO ;
	int		f = false ;
	if (!fvoid) {
	    cint	to = utimeout[uto_busy] ;
	    rs = SR_OK ;
	    if (! finit.testandset) {
	        if ((rs = mx.create) >= 0) ylikely {
	            void_f	b = ucinfo_forkatbefore ;
	            void_f	a = ucinfo_forkatafter ;
	            if ((rs = uc_forkatrec(b,a,a)) >= 0) ylikely {
	                if ((rs = uc_atexit(ucinfo_exit)) >= 0) ylikely {
	                    finitdone = true ;
	                    f = true ;
	                } /* end */
	                if (rs < 0) {
	                    uc_forkatexp(b,a,a) ;
			} /* end if (error) */
	            } /* end if (uc_forkat) */
	 	    if (rs < 0) {
		        mx.destroy() ;
		    } /* end if (error) */
	        } /* end if (ptm_create) */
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
	            } /* end */
	            return rsl ;
	        } ; /* end lambda (lamb) */
	        rs = tw(lamb) ;		/* <- time-watching occurs in there */
	    } /* end if (initialization) */
	} /* end if (not voided) */
	return (rs >= 0) ? f : rs ;
} /* end subroutine (ucinfo::init) */

int ucinfo::fini() noex {
	int		rs = SR_OK ;
	int		rs1 ;
	if (finitdone && (! fvoid.testandset)) {
	    {
	        ucinfo_alloc	*uap = &ao ;
	        if (uap->name) {
	            rs1 = umem.free(uap->name) ;
		    if (rs >= 0) rs = rs1 ;
	            uap->name = nullptr ;
	        } /* end if (memory-release) */
	        if (uap->aux) {
	            rs1 = umem.free(uap->aux) ;
		    if (rs >= 0) rs = rs1 ;
	            uap->aux = nullptr ;
	        } /* end if (memory-release) */
	    } /* end block */
	    {
	        void_f	b = ucinfo_forkatbefore ;
	        void_f	a = ucinfo_forkatafter ;
	        rs1 = uc_forkatexp(b,a,a) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end block */
	    {
	        rs1 = mx.destroy ;
		if (rs >= 0) rs = rs1 ;
	    } /* end block */
	    finit = false ;
	    finitdone = false ;
	} /* end if (was initialized) */
	return rs ;
} /* end subroutine (ucinfo::fini) */

int ucinfo::getname(ucinfo_infoname *unp) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (unp) ylikely {
	    memclear(unp) ;
	    if (sigblocker b ; (rs = b.start) >= 0) ylikely {
	        if ((rs = init()) >= 0) ylikely {
		    if ((rs = getname_setup()) >= 0) ylikely {
			*unp = name ;
		    }
	        } /* end if (init) */
	        rs1 = b.finish ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (sigblock) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (ucinfo::getname) */

int ucinfo::getname_setup() noex {
	int		rs = SR_OK ;
	if (ao.name == nullptr) {
	    if (setname tmp ; (rs = getname_load(&tmp)) >= 0) ylikely {
		rs = getname_install(&tmp) ;
	    } /* end if (ok) */
	} /* end if (setup needed) */
	return rs ;
} /* end method (ucinfo::getname_setup) */

int ucinfo::getname_load(setname *setp) noex {
	cint		usz = szof(UTSNAME) ;
	int		rs ;
	int		rs1 ;
	if (void *vp ; (rs = umem.mall(usz,&vp)) >= 0) ylikely {
	    if (UTSNAME *utsp = new(vp) UTSNAME ; utsp) ylikely {
                if ((rs = u_uname(utsp)) >= 0) ylikely {
                    cint    nlen = (szof(utsp->sysname) - 1) ;
                    int     sz = 0 ;
		    if (char *tp = strochr(utsp->nodename,'.')) {
			*tp = eos ;
		    } /* end if (strip any domain) */
                    sz += (lenstr(utsp->sysname,nlen) + 1) ;
                    sz += (lenstr(utsp->nodename,nlen) + 1) ;
                    sz += (lenstr(utsp->release,nlen) + 1) ;
                    sz += (lenstr(utsp->version,nlen) + 1) ;
                    sz += (lenstr(utsp->machine,nlen) + 1) ;
                    if (char *bp ; (rs = umem.mall(sz,&bp)) >= 0) ylikely {
                        setp->strp = bp ;
                        setp->tmpname.sysname = bp ;
                        bp = (strcpyw(bp,utsp->sysname,nlen) + 1) ;
                        setp->tmpname.nodename = bp ;
                        bp = (strcpyw(bp,utsp->nodename,nlen) + 1) ;
                        setp->tmpname.release = bp ;
                        bp = (strcpyw(bp,utsp->release,nlen) + 1) ;
                        setp->tmpname.version = bp ;
                        bp = (strcpyw(bp,utsp->version,nlen) + 1) ;
                        setp->tmpname.machine = bp ;
                        bp = (strcpyw(bp,utsp->machine,nlen) + 1) ;
                    } /* end if (memory-acquire) */
                } /* end if (u_uname) */
	        destroy_at(utsp) ;
	    } /* end if (UTSNAME) */
	    rs1 = umem.free(vp) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	return rs ;
} /* end method (ucinfo::getname_load) */

int ucinfo::getname_install(setname *setp) noex {
	int		rs ;
	int		rs1 ;
        if ((rs = uc_forklockbeg(-1)) >= 0) ylikely {
            if ((rs = mx.lockbeg) >= 0) ylikely {
                if (ao.name == nullptr) {
                    ao.name = setp->strp ;
                    name = setp->tmpname ;
                    setp->strp = nullptr ;
		} else {
		    umem.free(setp->strp) ;
		    setp->strp = nullptr ;
                } /* end */
                rs1 = mx.lockend ;
                if (rs >= 0) rs = rs1 ;
            } /* end if (mutex) */
            rs1 = uc_forklockend() ;
            if (rs >= 0) rs = rs1 ;
        } /* end if (forklock) */
	return rs ;
} /* end method (ucinfo::getname_install) */

int ucinfo::getaux(ucinfo_infoaux *uxp) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (uxp) ylikely {
	    memclear(uxp) ;
	    if (sigblocker b ; (rs = b.start) >= 0) ylikely {
	        if ((rs = init()) >= 0) ylikely {
		    if ((rs = getaux_setup()) >= 0) ylikely {
			*uxp = aux ;
		    }
	        } /* end if (init) */
	        rs1 = b.finish ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (sigblock) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (ucinfo::getaux) */

int ucinfo::getaux_setup() noex {
	int		rs = SR_OK ;
	if (ao.name == nullptr) {
	    if (setaux tmp ; (rs = getaux_load(&tmp)) >= 0) ylikely {
		rs = getaux_install(&tmp) ;
	    } /* end if (ok) */
	} /* end if (setup needed) */
	return rs ;
} /* end method (ucinfo::getaux_setup) */

int ucinfo::getaux_load(setaux *setp) noex {
	cint		usz = szof(auxinfo) ;
	int		rs ;
	int		rs1 ;
	if (void *vp ; (rs = umem.mall(usz,&vp)) >= 0) ylikely {
	    if (auxinfo *tap = new(vp) auxinfo ; tap) ylikely {
	        if ((rs = tap->start()) >= 0) ylikely {
                    if ((rs = tap->load()) >= 0) ylikely {
                        cint    nlen = tap->flen ;
                        int     sz = 0 ;
                        sz += (lenstr(tap->architecture,nlen) + 1) ;
                        sz += (lenstr(tap->platform,nlen) + 1) ;
                        sz += (lenstr(tap->hwprovider,nlen) + 1) ;
                        sz += (lenstr(tap->hwserial,nlen) + 1) ;
                        sz += (lenstr(tap->nisdomain,nlen) + 1) ;
                        if (char *bp ; (rs = umem.mall(sz,&bp)) >= 0) {
                            cchar   *sp ;
                            setp->strp = bp ;
		            {
                                setp->tmpaux.architecture = bp ;
                                sp = tap->architecture ;
                                bp = (strcpyw(bp,sp,nlen) + 1) ;
		            }
		            {
                                setp->tmpaux.platform = bp ;
                                sp = tap->platform ;
                                bp = (strcpyw(bp,sp,nlen) + 1) ;
		            }
		            {
                                setp->tmpaux.hwprovider = bp ;
                                sp = tap->hwprovider ;
                                bp = (strcpyw(bp,sp,nlen) + 1) ;
		            }
		            {
                                setp->tmpaux.hwserial = bp ;
                                sp = tap->hwserial ;
                                bp = (strcpyw(bp,sp,nlen) + 1) ;
		            }
		            {
                                setp->tmpaux.nisdomain = bp ;
                                sp = tap->nisdomain ;
                                bp = (strcpyw(bp,sp,nlen) + 1) ;
		            }
                        } /* end if (memory-acquire) */
                    } /* end if (ucinfo_auxload) */
	    	    rs1 = tap->finish() ;
	            if (rs >= 0) rs = rs1 ;
	        } /* end if (start-finish) */
	        destroy_at(tap) ;
	    } /* end if (auxinfo) */
	    rs1 = umem.free(vp) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	return rs ;
} /* end method (ucinfo::getaux_load) */

int ucinfo::getaux_install(setaux *setp) noex {
	int		rs ;
	int		rs1 ;
        if ((rs = uc_forklockbeg(-1)) >= 0) ylikely {
            if ((rs = mx.lockbeg) >= 0) ylikely {
                if (ao.aux == nullptr) {
                    ao.aux = setp->strp ;
                    aux = setp->tmpaux ;
                    setp->strp = nullptr ;
		} else {
		    umem.free(setp->strp) ;
		    setp->strp = nullptr ;
                } /* end if (memory-release) */
                rs1 = mx.lockend ;
                if (rs >= 0) rs = rs1 ;
            } /* end if (mutex) */
            rs1 = uc_forklockend() ;
            if (rs >= 0) rs = rs1 ;
        } /* end if (forklock) */
	return rs ;
} /* end method (ucinfo::getaux_install) */

int auxinfo::start() noex {
    	int		rs ;
	a = nullptr ;
	flen = 0 ;
	if ((rs = bufsizeget(bufsize_nn)) >= 0) ylikely {
	    cint	sz = (nfields * (rs + 1)) ;
	    flen = rs ;
	    if (void *vp ; (rs = umem.mall(sz,&vp)) >= 0) ylikely {
		int	ai = 0 ;
		a = charp(vp) ;
		{
		    architecture =	(a + ((flen + 1) * ai++)) ;
		    platform =		(a + ((flen + 1) * ai++)) ;
		    hwprovider =	(a + ((flen + 1) * ai++)) ;
		    hwserial =		(a + ((flen + 1) * ai++)) ;
		    nisdomain =		(a + ((flen + 1) * ai++)) ;
		} /* end block */
	    } /* end if (memory-acquire) */
	} /* end if (bufsizeget) */
	return rs ;
} /* end subroutine (auxinfo::start) */

int auxinfo::finish() noex {
    	int		rs = SR_OK ;
	int		rs1 ;
	if (a) ylikely {
	    rs1 = umem.free(a) ;
	    if (rs >= 0) rs = rs1 ;
	    a = nullptr ;
	} /* end if (memory-release) */
	flen = 0 ;
	return rs ;
} /* end method (auxinfo::finish) */

int auxinfo::load() noex {
	cint    	nlen = flen ;
	int		rs = SR_BUGCHECK ;
	int		sz = 0 ;
	if (a) ylikely {
	    rs = SR_OK ;
	    architecture	[0] = eos ;
	    platform		[0] = eos ;
	    hwprovider		[0] = eos ;
	    hwserial		[0] = eos ;
	    nisdomain		[0] = eos ;
	    for (cauto &req : sais) {
	        char	*nbuf = nullptr ;
	        switch (req) {
	        case SAI_ARCHITECTURE:
	            nbuf = architecture ;
		    break ;
	        case SAI_PLATFORM:
	            nbuf = platform ;
		    break ;
	        case SAI_HWPROVIDER:
	            nbuf = hwprovider ;
		    break ;
	        case SAI_HWSERIAL:
	            nbuf = hwserial ;
		    break ;
	        case SAI_RPCDOMAIN:
	            nbuf = nisdomain ;
		    break ;
	        } /* end switch */
	        if ((req >= 0) && nbuf) {
	            if ((rs = uc_sysauxinfo(nbuf,nlen,req)) >= 0) {
		        sz += (rs + 1) ;
		    } else if (rs == SR_NOTFOUND) {
		        rs = SR_OK ;
		        sz += 1 ;		/* for the NUL character */
	                nbuf[0] = eos ;
		    } /* end if */
	        } else {
		    sz += 1 ;
	        } /* end if */
	        if (rs < 0) break ;
	    } /* end for */
	} /* end if (non-null) */
	return (rs >= 0) ? sz : rs ;
} /* end method (auxinfo::load) */

local void ucinfo_forkatbefore() noex {
	ucinfo_data.forkatbefore() ;
} /* end subroutine */

local void ucinfo_forkatafter() noex {
	ucinfo_data.forkatafter() ;
} /* end subroutine */

local void ucinfo_exit() noex {
	if (cint rs = ucinfo_data.fini() ; rs < 0) {
	    ulogerror("ucinfo",rs,"exit-fini") ;
	} /* end */
} /* end subroutine (ucinfo_exit) */


