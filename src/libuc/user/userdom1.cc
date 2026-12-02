/* userdom MODULE (implementation) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* get user domain */
/* version %I% last-modified %G% */

#define	CF_DEBUG	1		/* debugging */

/* revision history:

	= 1998-05-06, David A­D­ Morano
	I made up this idea for supporting multiple domains on the
	same machine so that each user could have a different domain
	name. This idea of multiplexing a single machine to appear
	to be multiple different machines is becoming very important
	in the Internet age!

	= 2026-11-28, David A­D­ Morano
	I modularized this.

*/

/* Copyright © 1998,2026 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	userdomain

	Description:
	This subroutine looks up the given username and returns the
	domainname for that user.  Per-user domain names are optional
	and are administered through the file 'etc/userdomain' located
	relative to the programroot directory that is optionally
	supplied.  If no programroot is supplied, then '/' is used.
	This subroutine uses two different ways to read the USERDOMAIN
	DB based on the file it is in.  This is so that in addition
	to the file being "regular" it can also be (secretly) a
	network file or portal of some kind.

	Synopsis:
	int userdomain(cchar *pr,char *dbuf,int dlen,cchar *username) noex

	Arguments:
	pr		program-root
	dbuf		buffer to receive results (must be MAXPATHLEN in size)
	dlen		length of supplied buffer
	username	specified username to lookup

	Returns:
	>=0		length of returned domain-name
	<0		error (system-return)

	Notes:
	Format of file entries:
		username	domainname
	Note that this strategy of reading the "userdomain" file
	is obsoleted by the use of the 'id' (Internet Domain)
	key-value pair in the 'user_attr' DB of the system!

*******************************************************************************/

module ;

#include	<envstandards.h>	/* MUST be first to configure */
#include	<unistd.h>		/* POSIX® */
#include	<fcntl.h>		/* POSIX® */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<ucopen.h>		/* LIBUC */
#include	<ucdesc.h>		/* LIBUC */
#include	<estrings.h>		/* LIBUC */
#include	<bufsize.h>		/* LIBUC */
#include	<filemap.h>		/* LIBUC */
#include	<filer.h>		/* LIBUC */
#include	<snwcpy.h>		/* LIBUC */
#include	<rmx.h>			/* LIBUC |rmcomment(3uc)| */
#include	<sfx.h>			/* LIBUC */
#include	<mkpathx.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */
#include	<deb.hh>		/* LIBU |DPRINTF(3u)| */

#include	"userdom.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

module userdom ;

import libutil ;			/* |lenstr(3u)| */
import deb ;				/* debugging */

/* local defines */

#define	MAXMAPSZ	(2 * 1024 * 1024)

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif


/* local namespaces */

using std::destroy_at ;			/* subroutine */
using libuc::libmem ;			/* variable */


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

namespace {
    struct uargs {
	ccharp		un ;
	charp		dbuf ;
	int		dlen ;
	int		ul ;
	int		maxfilesz ;
	uargs(char *dp,int dl,cchar *u) noex : dbuf(dp), dlen(dl) {
	    un = u ;
	    ul = 0 ;
	    if (un) {
	        ul = lenstr(un) ;
 	    }
	} ; /* end ctor */
	int userdomer	(cchar *) noex ;
	int userdomerm	(cchar *) noex ;
	int userdomerf	(cchar *) noex ;
	int parseln	(cchar *,int) noex ;
    } ; /* end struct (uargs) */
} /* end namespace */


/* forward references */


/* local variables */

static vars	var ;
cint		maxfilesz	= MAXMAPSZ ;
cbool		f_debug		= CF_DEBUG ;


/* exported variables */


/* exported subroutines */

int userdom::popen(ccharp fn) noex {
    	cnullptr	np{} ;
    	cnothrow	nt{} ;
	int		rs = SR_FAULT ;
	int		rv = 0 ; /* return-value */
	DEBPRINTF("ent\n") ;
	if ((fn == np) || (fn[0] == eos)) {
	    fn = USERDOM_DEFDOMFN ;
	} /* end if (default-filename) */
	if (fn) ylikely {
	    rs = SR_INVALID ;
	    if (fn[0]) ylikely {
		if (static cint rsv = var ; (rs = rsv) >= 0) {
		    if ((rs = libmem.ml(&lbuf)) >= 0) {
			llen = rs ;
			if (ccharp cp ; (rs = libmem.strw(fn,-1,&cp)) >= 0) {
			    fname = cp ;
			} /* end if (memory-acquire) */
			if (rs < 0) {
			    libmem.free(lbuf) ;
			    lbuf = nullptr ;
			} /* end if (error) */
		    } /* end if (memory-acquire) */
		} /* end if (vars) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? rv : rs ;
} /* end subroutine (userdom::popen) */

int userdom::pclose() noex {
    	int		rs = SR_NOTOPEN ;
	int		rs1 ;
	DEBPRINTF("ent\n") ;
	if (strp) ylikely {
	    rs = SR_OK ;
	    if (fname) {
		voidp vp = voidp(fname) ;
		rs1 = libmem.free(vp) ;
		if (rs >= 0) rs = rs1 ;
		strp = nullptr ;
	    } /* end */
	    if (lbuf) ylikely {
		rs1 = libmem.free(lbuf) ;
		if (rs >= 0) rs = rs1 ;
		lbuf = nullptr ;
		llen = 0 ;
	    } /* end if (memory-release) */
	} /* end if (open) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (userdom::pclose) */

int userdom::find(char *dbuf,int dlen,ccharp un) noex {
	int		rs = SR_FAULT ;
	int		len = 0 ;
	if (dbuf && un) ylikely {
	    rs = SR_INVALID ;
	    dbuf[0] = eos ;
	    if (un[0]) ylikely {
	        uargs	a(dbuf,dlen,un) ;
		rs = a.userdomer(fname) ;
		len = rs ;
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (userxdomain) */


/* local subroutines */

int uargs::userdomer(cchar *fname) noex {
	int		rs ;
	int		len = 0 ;
	if (ustat sb ; (rs = u_stat(fname,&sb)) >= 0) ylikely {
	    if (S_ISREG(sb.st_mode) && (sb.st_size < maxfilesz)) {
		rs = userdomerm(fname) ;
		len = rs ;
	    } else {
		rs = userdomerf(fname) ;
		len = rs ;
	    } /* end if (type of file) */
	} /* end if (stat) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (uargs::userdomer) */

int uargs::userdomerm(cchar *fname) noex {
	csize		mfsize = size_t(maxfilesz) ;
	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	if (filemap udf ; (rs = udf.open(fname,mfsize)) >= 0) ylikely {
	    for (ccharp lp ; (rs = udf.getln(&lp)) > 0 ; ) {
	        if (int ll ; (ll = rmcomment(lp,rs)) > 0) {
                    rs = parseln(lp,ll) ;
                    len = rs ;
                } /* end if (rmcomment) */
                if ((rs < 0) || (len > 0)) break ;
            } /* end for (reading lines) */
            rs1 = udf.close ;
            if (rs >= 0) rs = rs1 ;
        } /* end if (opened file) */
	return (rs >= 0) ? len : rs ;
} /* end method (uargs::userdomerm) */

int uargs::userdomerf(cchar *fname) noex {
	int		rs ;
	int		rs1 ;
	int		len = 0 ;
	if (char *lbuf ; (rs = lm_ml(&lbuf)) >= 0) ylikely {
	    cint	of = O_RDONLY ;
	    cint	llen = rs ;
	    cmode	om = 0 ;
	    if ((rs = uc_open(fname,of,om)) >= 0) {
	        cint	fd = rs ;
	        if (filer b ; (rs = b.start(fd,0z,0,0)) >= 0) {
	            while ((rs = b.readln(lbuf,llen,-1)) > 0) {
			if (int ll ; (ll = rmcomment(lbuf,rs)) > 0) {
	                    rs = parseln(lbuf,ll) ;
	                    len = rs ;
			} /* end if (rmcomment) */
	                if ((rs < 0) || (len > 0)) break ;
	            } /* end while (reading lines) */
	            rs1 = b.finish ;
		    if (rs >= 0) rs = rs1 ;
	        } /* end if (filer) */
	        rs1 = uc_close(fd) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end if (opened file) */
	    rs1 = lm_free(lbuf) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	return (rs >= 0) ? len : rs ;
} /* end method (uargs::userdomerf) */

int uargs::parseln(cchar *lbuf,int llen) noex {
	int		rs = SR_OK ;
	int		sl = llen ;
	int		len = 0 ; /* return-value */
	cchar		*sp = lbuf ;
	cchar		*cp ;
	if (int cl ; (cl = sfnext(sp,sl,&cp)) > 0) {
	    if ((cl == ul) && (cmpstrw(un,cp,cl) == 0)) {
	        sl -= intconv((cp + cl) - sp) ;
	        sp = (cp + cl) ;
	        if ((cl = sfnext(sp,sl,&cp)) > 0) {
	            rs = snwcpy(dbuf,dlen,cp,cl) ;
		    len = rs ;
	        } /* end if (sfnext) */
	    } /* end if (username match) */
	} /* end if (sfnext) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (uargs::parseln) */

vars::operator int () noex {
    	int		rs ;
	if ((rs = bufsizeget(bufsize_ml)) >= 0) ylikely {
	    maxlinelen = rs ;
	} /* end */
	return rs ;
} /* end method (vars::operator) */

void userdom::dtor() noex {
	if (cint rs = close ; rs < 0) {
	    ulogerror("userdom",rs,"fini-close") ;
	} /* end */
} /* end method (userdom::dtor) */

int userdom_st::operator () (ccharp fn) noex {
    	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case 0:
	        rs = op->popen(fn) ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
    	return rs ;
} /* end method (userdom_st::operator) */

int userdom_co::operator () (int) noex {
    	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case 0:
	        rs = op->pclose() ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
    	return rs ;
} /* end method (userdom_st::operator) */


