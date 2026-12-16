/* posixdir_prime MODULE (implementation) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* helper interface to POSIX |dirent(3c)| facility */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-23, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	posixdir

	Description:
	This object provides a helper interface to the POSIX©
	|dirent(3c)| facility.  This is badly needed on such a 
	poorly designed interface that the standard POSIX© crap is.

	Comments:
	Laughing!  I am laughing at how bad it is to use the interface
	that both the original UNIX© people and the POSIX© people
	settled on.  And even with this make-shift helper object,
	there is no standardized thread-safe way to read directory
	entries -- which I tend to do ALL OF THE TIME!  It is left
	to a higher-level interface (in the present case the object
	FSDIR) to finally get a thread-safe interface to read
	directoy entries!

*******************************************************************************/

module ;

#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/types.h>		/* POSIX® |dir| + |dirent| */
#include	<unistd.h>		/* POSIX® */
#include	<cerrno>		/* CSTD */
#include	<climits>		/* CSTD |INT_MAX| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<algorithm>		/* C++STD |min(3c++)| + |max(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usysflag.h>		/* LIBU */
#include	<usupport.h>		/* LIBU */
#include	<ufileop.h>		/* LIBU |u_pathconf(3u)| */
#include	<umem.hh>		/* LIBU */
#include	<errtimer.hh>		/* LIBU */
#include	<intsat.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"posixdir.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

module posixdir;

import libutil ;			/* |memclear(3u)| */
import ulibvals ;

/* local defines */

#if	defined(SYSHAS_READDIRR) && (SYSHAS_READDIRR > 0)
#define	F_READDIRR	1
#else
#define	F_READDIRR	0
#endif


/* imported namespaces */

using std::min ;			/* subroutine-template */
using std::max ;			/* subroutine-template */
using libu::snwcpy ;			/* subroutine */
using libu::umem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct vars {
	int		maxnamelen ;
	operator int () noex ;
    } ; /* end struct (vars) */
} /* end namespace */


/* forward references */


/* local variables */

static vars		var ;
constexpr bool		f_readdirr = F_READDIRR ;


/* exported variables */


/* exported subroutines */

int posixdir::open(cchar *fn) noex {
	int		rs = SR_FAULT ;
	if (fn) ylikely {
	    rs = SR_INVALID ;
	    if (fn[0]) ylikely {
		if (static cint rsv = var ; (rs = rsv) >= 0) ylikely {
	            if ((rs = bufbeg(fn)) >= 0) ylikely {
	                fname = fn ;
	                if ((rs = callout(&posixdir::diropen)) >= 0) {
			    magval = POSIXDIR_MAGIC ;
			} /* end */
			if (rs < 0) {
			    bufend() ;
			} /* end if (error) */
	            } /* end if (bufbeg) */
		} /* end if (vars) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return rs ;
} /* end method (posixdir::open) */

int posixdir::iclose() noex {
	int		rs ;
	int		rs1 ;
	if ((rs = magic) >= 0) ylikely {
	    if (dirp) {
	        rs1 = callout(&posixdir::dirclose) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    if (debuf) {
	        rs1 = bufend() ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    magval = 0 ;
	} /* end if (magic) */
	return rs ;
} /* end method (posixdir::iclose) */

int posixdir::read(dirent *ep,char *dbuf,int dlen) noex {
	int		rs ;
	if ((rs = magic(ep,dbuf)) >= 0) ylikely {
	    rs = SR_INVALID ;
	    if (dlen > 0) ylikely {
		dep = ep ;
	        nbuf = dbuf ;
	        nlen = dlen ;
	        rs = callout(&posixdir::dirread) ;
	    } /* end if (valid) */
	} /* end if (non-null) */
	return rs ;
} /* end method (posixdir::read) */

int posixdir::itell(mut off_t *fop) noex {
    	int		rs ;
	if ((rs = magic) >= 0) ylikely {
	    sop = fop ;
	    rs = callout(&posixdir::dirtell) ;
	} /* end if (magic) */
	return rs ;
} /* end method (posixdir::itell) */

int posixdir::seek(off_t o) noex {
    	int		rs ;
	if ((rs = magic) >= 0) ylikely {
	    so = o ;
	    rs = callout(&posixdir::dirseek) ;
	} /* end if (magic) */
	return rs ;
} /* end method (posixdir::seek) */

int posixdir::irewind() noex {
    	int		rs ;
	if ((rs = magic) >= 0) ylikely {
	    rs = callout(&posixdir::dirrewind) ;
	} /* end if (magic) */
	return rs ;
} /* end method (posixdir::irewind) */


/* local subroutines */

int posixdir::bufbeg(cchar *fn) noex {
	int		rs ;
	if_constexpr (f_readdirr) {
	    cint	req = _PC_NAME_MAX ;
	    if ((rs = u_pathconf(fn,req,nullptr)) >= 0) {
	        cint	dsz = (max(var.maxnamelen,rs) + szof(dirent)) + 1 ;
		if (void *vp ; (rs = umem.mall(dsz,&vp)) >= 0) {
		    debuf = (dirent *) vp ;
		    memclear(vp,dsz) ;
		} /* end if (memory-acquire) */
	    } /* end if (u_pathconf) */
	} else {
	    rs = SR_OK ;
	} /* end if_constexpr (f_readdirr) */
	return rs ;
} /* end method (posixdir::bufbeg) */

int posixdir::bufend() noex {
    	int		rs = SR_OK ;
	int		rs1 ;
	if (debuf) ylikely {
	    rs1 = umem.free(debuf) ;
	    if (rs >= 0) rs = rs1 ;
	    debuf = nullptr ;
	    delen = 0 ;
	} /* end if (memory-release) */
	return rs ;
} /* end method (posixdir::bufend) */

int posixdir::callout(posixdir_m m) noex {
        errtimer    to_again	= utimeout[uto_again] ;
        errtimer    to_nomem	= utimeout[uto_nomem] ;
        errtimer    to_nosr	= utimeout[uto_nosr] ;
        errtimer    to_nobufs	= utimeout[uto_nobufs] ;
        errtimer    to_io	= utimeout[uto_io] ;
        reterr      r ;
	int		rs ;
        repeat {
            if ((rs = (this->*m)()) < 0) {
                r(rs) ;             /* <- default is to exit */
                switch (rs) {
                case SR_AGAIN:
                    r = to_again(rs) ;
                    break ;
                case SR_NOMEM:
                    r = to_nomem(rs) ;
                    break ;
                case SR_NOSR:
                    r = to_nosr(rs) ;
                    break ;
                case SR_NOBUFS:
                    r = to_nobufs(rs) ;
                    break ;
                case SR_IO:
                    r = to_io(rs) ;
                    break ;
                case SR_INTR:
                    r(false) ;
                    break ;
                } /* end switch */
		rs = r ;
            } /* end if (error) */
        } until ((rs >= 0) || r.fexit) ;
	return rs ;
} /* end method (posixdir::callout) */

int posixdir::diropen() noex {
	int		rs = SR_OK ;
	errno = 0 ;
	if (DIR *p ; (p = opendir(fname)) != nullptr) ylikely {
	    dirp = p ;
	} else {
	    rs = (neg errno) ;
	} /* end if */
	return rs ;
} /* end method (posixdir::diropen) */

int posixdir::dirclose() noex {
	int		rs = SR_NOTOPEN ;
	if (dirp) {
	    errno = 0 ;
	    rs = SR_OK ;
	    if (unixret_t rc = closedir(dirp) ; rc < 0) {
	        rs = (neg errno) ;
	    } /* end if (error) */
	    dirp = nullptr ;
	} /* end if (open) */
	return rs ;
} /* end method (posixdir::dirclose) */

int posixdir::dirread() noex {
    	cnullptr	np{} ;
    	cint		desz = szof(dirent) ;
	int		rs = SR_NOTOPEN ;
	if (dirp) ylikely {
	    dirent *p ; /* used-multiple-times */
	    errno = 0 ;
	    if_constexpr (f_readdirr) {
	        if (errno_t ec ; (ec = readdir_r(dirp,debuf,&p)) == 0) {
		    if (p) {
	                cint	nl = int(p->d_namlen & INT_MAX) ;
		        memcopy(dep,p,desz) ;
	                rs = snwcpy(nbuf,nlen,p->d_name,nl) ;
		    } else {
	                rs = (neg errno) ;	/* <- EOF condition */
		    } /* end */
	        } else {
	            rs = (neg ec) ;
	        } /* end */
	    } else {
	        if ((p = readdir(dirp)) != np) {
	            cint	nl = int(p->d_namlen & INT_MAX) ;
		    memcopy(dep,p,desz) ;
	            rs = snwcpy(nbuf,nlen,p->d_name,nl) ;
	        } else {
	            rs = (neg errno) ;		/* <- EOF condition */
	        } /* end */
	    } /* end if_constexpr (f_readdirr) */
	} /* end if (open) */
	return rs ;
} /* end method (posixdir::dirread) */

int posixdir::dirtell() noex {
	int		rs = SR_NOTOPEN ;
	if (dirp) ylikely {
	    long	loff{} ;
	    errno = 0 ;
  	    loff = telldir(dirp) ;
	    if ((rs = (neg errno)) >= 0) {
	        so = off_t(loff) ;
	        if (sop) *sop = so ;
	        rs = intsat(loff) ;	/* |off_t| is weird on Sarwin */
	    } else {
	        if (sop) *sop = 0z ;
	    } /* end */
	} /* end if (open) */
	return rs ;
} /* end method (posixdir::dirtell) */

int posixdir::dirseek() noex {
    	int		rs = SR_NOTOPEN ;
	if (dirp) ylikely {
	    long	loff = long(so) ;
	    errno = 0 ;
	    seekdir(dirp,loff) ;
	    rs = (neg errno) ;
	} /* end if (open) */
	return rs ;
} /* end method (posixdir::dirseek) */

int posixdir::dirrewind() noex {
    	int		rs = SR_NOTOPEN ;
	if (dirp) ylikely {
	    errno = 0 ;
	    rewinddir(dirp) ;
	    rs = (neg errno) ;
	} /* end if (open) */
	return rs ;
} /* end method (posixdir::dirrewind) */

void posixdir::dtor() noex {
    	if (cint rs = close ; rs < 0) {
	    ulogerror("posixdir",rs,"dtor-close") ;
	} /* end */
} /* end method */

int posixdir_te::operator () (mut off_t *fop) noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case posixdirmem_rewind:
		rs = op->itell(fop) ;
		break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (posixdir_te::operator) */

posixdir_co::operator int () noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case posixdirmem_rewind:
	        rs = op->irewind() ;
	        break ;
	    case posixdirmem_close:
	        rs = op->iclose() ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (posixdir_co::operator) */

vars::operator int () noex {
    	int		rs ;
	if ((rs = ulibval.maxnamelen) >= 0) ylikely {
	    maxnamelen = rs ;
	} /* end */
	return rs ;
} /* end method (vars::operator) */


