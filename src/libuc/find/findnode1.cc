/* findnode MODULE (implmentation) */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* find a node in the system HOSTS file and return a domain if found */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

/* revision history:

	= 1998-03-01, David A­D­ Morano
	The subroutine was written from scratch. It is modeled after
	many other variations that I have written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	findnode

	Description:
	This subroutines just searches a list of directories for a
	specified file.

	Synopsis:
    	int findnode::open	(findnode *op,ccharp fn) noex
    	int findnode::find	(findnode *op,char *rb,int rl,ccharp nn) noex
    	int findnode::close	(findnode *op) noex

	Arguments:
	op		object pointer
	fn		optional source file-name (c-string pointer)
	rb		result buffer pointer
	rl		result buffer length
	nn		node-name (c-string) to search for

	Returns:
	>=0		file was found and this is the resulting plen
	<0		error (system-return)

*******************************************************************************/

module ;

#include	<envstandards.h>	/* must be ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ucmem.h>		/* LIBUC */
#include	<bufsize.h>		/* LIBUC */
#include	<sncpy.h>		/* LIBUC */
#include	<strn.h>		/* LIBUC |strnchr(3uc)| */
#include	<rmx.h>			/* LIBUC |rmslashes(3uc)| */
#include	<sfx.h>			/* LIBUC |sfcontent(3uc)| */
#include	<six.h>			/* LIBUC |sfxchr(3uc)| */
#include	<isnot.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */
#include	<deb.hh>		/* LIBU |DPRINTF(3u)| */

#include	"findnode.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

module findnode ;

import libutil ;			/* |lenstr(3u)| */
import deb ;				/* debugging */

/* local defines */

#ifndef	CF_DEBUG
#define	CF_DEBUG	1		/* debugging */
#endif


/* imported namespaces */

using std::destroy_at ;			/* subroutine */
using libuc::mem ;			/* variable */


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


/* forward references */


/* local variables */

static vars	var ;
cchar		locdom[]	= "local" ;
cbool		f_debug		= CF_DEBUG ;


/* exported variables */


/* exported subroutines */

int findnode::popen(ccharp fn) noex {
    	cnullptr	np{} ;
    	cnothrow	nt{} ;
	int		rs = SR_FAULT ;
	int		rv = 0 ; /* return-value */
	DEBPRINTF("ent\n") ;
	if ((fn == np) || (fn[0] == eos)) {
	    fn = FINDNODE_HOSTSFN ;
	} /* end if (default-filename) */
	if (fn) ylikely {
	    rs = SR_INVALID ;
	    if (fn[0]) ylikely {
		if (static cint rsv = var ; (rs = rsv) >= 0) {
		    if ((rs = mem.ml(&lbuf)) >= 0) {
			cint ssz = szof(ucstream) ;
			llen = rs ;
			if (voidp vp{} ; (rs = mem.mall(ssz,&vp)) >= 0) {
			    if ((strp = new(nt) ucstream) != np) {
				if ((rs = strp->open(fn)) >= 0) {
				    fl.open = true ;
				    rv = rs ;
				} /* end if (ucstream_open) */
				DEBPRINTF("ucstream_open() rs=%d\n",rs) ;
			    } /* end if (new-ucstream) */
			    if (rs < 0) {
				mem.free(vp) ;
				strp = nullptr ;
			    } /* end if (error) */
			} /* end if (memory-acquire) */
			if (rs < 0) {
			    mem.free(lbuf) ;
			    lbuf = nullptr ;
			} /* end if (error) */
		    } /* end if (memory-acquire) */
		} /* end if (vars) */
	    } /* end if (rmslash) */
	} /* end if (non-null) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? rv : rs ;
} /* end subroutine (findnode::popen) */

int findnode::pclose() noex {
    	int		rs = SR_NOTOPEN ;
	int		rs1 ;
	DEBPRINTF("ent\n") ;
	if (strp) ylikely {
	    rs = SR_OK ;
	DEBPRINTF("mid1 rs=%d\n",rs) ;
		if (fl.open) {
		    rs1 = strp->close ;
		    if (rs >= 0) rs = rs1 ;
		    fl.open = false ;
		} /* end */
	DEBPRINTF("mid2 rs=%d\n",rs) ;
		{
		    destroy_at(strp) ;
		} /* end */
	DEBPRINTF("mid3 rs=%d\n",rs) ;
		{
		    rs1 = mem.free(strp) ;
		    if (rs >= 0) rs = rs1 ;
		    strp = nullptr ;
		} /* end */
	DEBPRINTF("mid4 rs=%d\n",rs) ;
	    if (lbuf) ylikely {
		rs1 = mem.free(lbuf) ;
		if (rs >= 0) rs = rs1 ;
		lbuf = nullptr ;
		llen = 0 ;
	    } /* end if (memory-release) */
	} /* end if (open) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (findnode::pclose) */

namespace {
    struct finder {
	ucstream	*strp ;
	charp		lbuf ;
	int		llen ;
	finder(ucstream *p,char *lp,int ll) noex : strp(p) {
	    lbuf	= lp ;
	    llen	= ll ;
	} /* end ctor */
	int operator () (char *rb,int rl,ccp n) noex ;
	int procln(char *,int,ccp,ccp,int) noex ;
    } ; /* end struct (finder) */
} /* end namespace */

int finder::operator () (char *rb,int rl,ccp nn) noex {
    	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	if ((rs = strp->rewind) >= 0) {
	    while ((rs = strp->readln(lbuf,llen)) > 0) {
	DEBPRINTSTR("readln() ln=",lbuf,rs) ;
		ccharp sp ;
		if (int sl ; (sl = sfcontent(lbuf,rs,&sp)) > 0) {
	DEBPRINTSTR("content() ln=",sp,sl) ;
		    rs = procln(rb,rl,nn,sp,sl) ;
		    len = rs ;
		} /* end if (sfcontent) */
		if ((rs < 0) || (len > 0)) break ;
	    } /* end while */
	} /* end if (ucstream_rewind) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (finder::operator) */

int finder::procln(char *rb,int rl,ccp nn,ccp sp,int sl) noex {
    	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	ccharp		cp ;
	DEBPRINTSTR("ent ln=",sp,sl) ;
	if (int cl ; (cl = sfnext(sp,sl,&cp)) > 0) {
	    sl -= intconv((cp + cl) - sp) ;
	    sp = (cp + cl) ;
	    while ((cl = sfnext(sp,sl,&cp)) > 0) {
	        DEBPRINTSTR("next=",cp,cl) ;
	        if (int ni ; (ni = siochr(cp,cl,'.')) > 0) {
	            DEBPRINTSTR("before-dot=",cp,ni) ;
		    if (cmpstrn(nn,cp,ni) == 0) {
	                DEBPRINTF("cmp EQ\n") ;
		        ccharp dop ;
		        if (int dol ; (dol = sfdomain(cp,cl,&dop)) > 0) {
			    DEBPRINTSTR("dn=",dop,dol) ;
			    if (cmpstrn(locdom,dop,dol) != 0) {
		                rs = sncpy(rb,rl,dop,dol) ;
			        len = rs ;
			    } /* end if (not-local) */
	                } /* end if (sfdomain) */
		    } /* end if (cmpstr) */
	        } /* end if (sfdomain) */
	        sl -= intconv((cp + cl) - sp) ;
	        sp = (cp + cl) ;
	        if ((rs < 0) || (len > 0)) break ;
	    } /* end while */
	} /* end if */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (finder::procln) */

int findnode::find(char *rbuf,int rlen,ccharp nn) noex {
    	int		rs = SR_FAULT ;
	int		len = 0 ; /* return-value */
	if (rbuf && nn) ylikely {
	    rs = SR_INVALID ;
	    if (nn[0]) ylikely {
	        rs = SR_NOTOPEN ;
	        if (strp) ylikely {
		    finder fo(strp,lbuf,llen) ;
		    rs = fo(rbuf,rlen,nn) ;
		    len = rs ;
	        } /* end if (open) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (findnode::find) */


/* local subroutines */

vars::operator int () noex {
    	int		rs ;
	if ((rs = bufsizeget(bufsize_ml)) >= 0) ylikely {
	    maxlinelen = rs ;
	} /* end */
	return rs ;
} /* end method (vars::operator) */

int findnode_st::operator () (ccharp fn) noex {
    	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case 0:
	        rs = op->popen(fn) ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
    	return rs ;
} /* end method (findnode_st::operator) */

int findnode_co::operator () (int) noex {
    	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case 0:
	        rs = op->pclose() ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
    	return rs ;
} /* end method (findnode_st::operator) */


