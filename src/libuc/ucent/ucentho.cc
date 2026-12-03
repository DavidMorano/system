/* ucentho SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* UCENTHO object management */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */
#define	CF_LOADER	1		/* user loader code */

/* revision history:

	= 1998-03-23, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	uc_entho{x}

	Description:
	These subroutines facilitate read-nnly access to the the
	system HOSTS database.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<new>			/* C++STD |nothrow(3c++)| */
#include	<algorithm>		/* C++STD |min(3c++)| + |max(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<uinet.h>		/* LIBU |AF_INT{x}(3u)| */
#include	<ucinet.h>		/* LIBUC */
#include	<storeitem.h>		/* LIBUC */
#include	<sbuf.h>		/* LIBUC */
#include	<vechand.h>		/* LIBUC */
#include	<strn.h>		/* LIBUC */
#include	<sfx.h>			/* LIBUC */
#include	<six.h>			/* LIBUC */
#include	<intceil.h>		/* LIBUC */
#include	<cfdec.h>		/* LIBUC */
#include	<inetconv.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */
#include	<deb.hh>		/* LIBU */

#include	"ucentxx.hh"
#include	"ucgetho.h"		/* |uc_getho{x}(3uc)| */
#include	"ucentho.h"

#pragma		GCC dependency		"mod/libutil.ccm"
#pragma		GCC dependency		"mod/deb.ccm"

import libutil ;			/* |memclear(3u)| */
import deb ;				/* debugging */

/* local defines */

#define	HOE	ucentho
#define	CHOE	const ucentho
#define	SI	storeitem

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif
#ifndef	CF_LOADER
#define	CF_LOADER	1		/* user loader code */
#endif


/* imported namespaces */

using std::min ;			/* subroutine-template */
using std::max ;			/* subroutine-template */
using ucent::si_loadnames ;		/* local group support subroutine */
using ucent::si_loadname ;		/* local group support subroutine */
using ucent::si_copystr ;		/* local group support subroutine */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* local variables */

constexpr int		inet4addrlen	= int(INET4ADDRLEN) ;
constexpr int		inet6addrlen	= int(INET6ADDRLEN) ;
constexpr int		inetxaddrlen	= max(inet4addrlen,inet6addrlen) ;
constexpr int		astrlen		= int(INETX_ADDRSTRLEN) ;
constexpr bool		f_debug		= CF_DEBUG ;


/* forward references */

local int ucentho_parseaddr	(HOE *,SI *,cchar *,int) noex ;
local int ucentho_parsestrs	(HOE *,SI *,cchar *,int) noex ;
local int ucentho_formataddr	(HOE *,sbuf *) noex ;
local int ucentho_formatname	(HOE *,sbuf *) noex ;

local inline int getaflen(int) noex ;
local inline int lenptrarr(cvoidpp)  noex ;


/* local variables */


/* exported variables */


/* exported subroutines */

int ucentho::parse(char *ebuf,int elen,cchar *sp,int sl) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (ebuf && sp) ylikely {
	    HOSTENT *hep = this ;
	    if (sl < 0) sl = lenstr(sp) ;
	    memclear(hep) ;
	    h_addrtype = AF_INET4 ;	/* <- mandatory */
	    if (storeitem si ; (rs = si.start(ebuf,elen)) >= 0) ylikely {
	        cchar	*cp{} ;
		if (int idx ; (idx = sichr(sp,sl,'#')) >= 0) {
		    sl = idx ;
		} /* end if */
	        for (int cl, fi = 0 ; (cl = sfnext(sp,sl,&cp)) > 0 ; ) {
	            cchar	**vpp = nullptr ;
	            switch (fi++) {
	            case 0:
	                rs = ucentho_parseaddr(this,&si,cp,cl) ;
	                break ;
	            case 1:
	                vpp = ccharpp(&h_name) ;
	                break ;
	            case 2:
	                rs = ucentho_parsestrs(this,&si,cp,cl) ;
	                break ;
	            } /* end switch */
		    if ((rs >= 0) && vpp) {
	        	rs = si.strw(cp,cl,vpp) ;
		    } /* end */
	            sl -= intconv((cp + cl) - sp) ;
	            sp = (cp + cl) ;
	            if (rs < 0) break ;
	        } /* end for */
	        rs1 = si.finish ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (storeitem) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (ucentho::parse) */

namespace {
    struct loader {
	ucentho		*lep ;
	con ucentho	*oep ;
	loader(ucentho *lp,con ucentho *op) noex : lep(lp), oep(op) { } ;
	int operator ()	(charp,int) noex ;
	int ldmisc	(storeitem *) noex ;
	int ldname	(storeitem *) noex ;
	int ldaliases	(storeitem *) noex ;
	int ldaddresses	(storeitem *) noex ;
    } ; /* end struct (loader) */
    typedef int (loader::*loader_m)(storeitem *) noex ;
} /* end namespace */

#if	CF_LOADER
constexpr loader_m	loads[] = {
    	&loader::ldmisc,
    	&loader::ldname,
    	&loader::ldaliases,
    	&loader::ldaddresses,
} ; /* end array (loads) */
int ucentho::load(char *rbuf,int rlen,con ucentho *chop) noex {
    	int		rs = SR_FAULT ;
	DEBPRINTF("ent ×\n") ;
	if (rbuf && chop) ylikely {
	    loader lo(this,chop) ;
	    memclear(this) ;
	    rs = lo(rbuf,rlen) ;
	} /* end if (non-null) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (ucentho::load) */
int loader::operator () (charp rbuf,int rlen) noex {
    	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	if (storeitem si ; (rs = si.start(rbuf,rlen)) >= 0) ylikely {
	    for (cauto &m : loads) {
		rs = (this->*m)(&si) ;
		len += rs ;
		if (rs < 0) break ;
	    } /* end for */
	    rs1 = si.finish ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (storeitem) */
	return (rs >= 0) ? len : rs ;
} /* end method (loader::operator) */
int loader::ldmisc(storeitem *) noex {
    	int		rs = SR_OK ;
	lep->h_addrtype	= oep->h_addrtype ;
	lep->h_length	= oep->h_length ;
	return rs ;
} /* end method (loader::ldmisc) */
int loader::ldname(storeitem *sip) noex {
    	int		rs ;
	int		len = 0 ; /* return-value */
	ccharp		sp = oep->h_name ;
	if (ccp rp ; (rs = sip->strw(sp,-1,&rp)) >= 0) {
	    len += (lenstr(sp) + 1) ;
	    lep->h_name = cast_const<charp>(rp) ;
	} /* end */
	return (rs >= 0) ? len : rs ;
} /* end method (loader::ldname) */
int loader::ldaliases(storeitem *sip) noex {
    	int		rs = SR_OK ;
	int		inc = 0 ; /* return-value */
	if (con mainv aa = oep->h_aliases) {
	    if (ccharpp p ; (rs = sip->strtab(&p,aa)) >= 0) {
		inc = rs ;
		lep->h_aliases = cast_const<charpp>(p) ;
	    } /* end if (storeitem_strtab) */
	} else {
	    lep->h_aliases = nullptr ;
	} /* end if (had aliases) */
	return (rs >= 0) ? inc : rs ;
} /* end method (loader::ldaliases) */
int loader::ldaddresses(storeitem *sip) noex {
    	int		rs = SR_OK ;
	int		inc = 0 ; /* return-value */
	if (charpp addrs = oep->h_addr_list) {
	    cint n = lenstrarr(addrs) ;
	    if (void **vpp{} ; (rs = sip->ptab(n,&vpp)) >= 0) {
		ccharpp ra = ccharpp(vpp) ;
		cint esz = szof(uint) ;
		inc += rs ;
		for (int i = 0 ; (rs >= 0) && (i < n) ; i += 1) {
	            rs = sip->buf(addrs[i],esz,(ra + i)) ;
		    inc += rs ;
		} /* end for */
		vpp[n] = nullptr ;
		lep->h_addr_list = cast_const<charpp>(ra) ;
	    } /* end if (storeitem_ptab) */
	} /* end if (had addresses) */
	return (rs >= 0) ? inc : rs ;
} /* end method (loader::ldaddresses) */
#else /* CF_LOADER */
int ucentho::load(char *rbuf,int rlen,con ucentho *chop) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	DEBPRINTF("ent\n") ;
	if (rbuf && chop) ylikely {
	    HOSTENT *hep = this ;
	    *hep = *chop ; /* shallow copy */
	DEBPRINTF("mid1\n") ;
	DEBPRINTF("other h_length=%d\n",chop->h_length) ;
	    if (storeitem si ; (rs = si.start(rbuf,rlen)) >= 0) ylikely {
	DEBPRINTF("storeitem_start() rs=%d\n",rs) ;
	        if (chop->h_aliases) {
	            cint	n = lenstrarr(chop->h_aliases) ;
	DEBPRINTF("mid3 n=%d rs=%d\n",n,rs) ;
	            if (void **tab{} ; (rs = si.ptab(n,&tab)) >= 0) {
		        cchar	**aliases = ccharpp(chop->h_aliases) ;
		        int	i ; /* used-afterwards */
	                h_aliases = charpp(tab) ;
	DEBPRINTF("mid4 rs=%d\n",rs) ;
	                for (i = 0 ; chop->h_aliases[i] ; i += 1) {
	                    rs = si_copystr(&si,(h_aliases + i),aliases[i]) ;
	DEBPRINTF("si_copystr() rs=%d\n",rs) ;
	                    if (rs < 0) break ;
	                } /* end for */
	DEBPRINTF("for-out rs=%d\n",rs) ;
	                h_aliases[i] = nullptr ;
	            } /* end if (storeitem-ptab) */
	DEBPRINTF("ptab-out rs=%d\n",rs) ;
	        } else {
		    h_aliases = nullptr ;
	        } /* end if (aliases) */
		if (rs >= 0) {
		    rs = si_copystr(&si,&h_name,chop->h_name) ;
		} /* end if (ok) */
	        rs1 = si.finish ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (storeitem) */
	DEBPRINTF("storeitem-out rs=%d\n",rs) ;
	} /* end if (non-null) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (ucentho::load) */
#endif /* CF_LOADER */

int ucentho::format(char *rbuf,int rlen) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (rbuf) ylikely { 
	    if (sbuf b ; (rs = b.start(rbuf,rlen)) >= 0) ylikely {
	        for (int i = 0 ; i < 3 ; i += 1) {
	            if (i > 0) rs = b.chr(' ') ;
	            if (rs >= 0) ylikely {
	                switch (i) {
	                case 0:
			    rs = ucentho_formataddr(this,&b) ;
	                    break ;
	                case 1:
			    rs = ucentho_formatname(this,&b) ;
	                    break ;
	                case 2:
			    if (h_aliases) {
				cchar	**sv = ccharpp(h_aliases) ;
				rs = b.strs(' ',sv) ;
			    } /* end */
	                    break ;
	                } /* end switch */
	            } /* end if */
	            if (rs < 0) break ;
	        } /* end for */
	        rs1 = b.finish ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (sbuf) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (ucentho::format) */

int ucentho::size() noex {
	int		rs = SR_OK ;
	int		sz = 1 ;
	if (h_name) {
	    sz += (lenstr(h_name) + 1) ;
	} /* end */
	if (h_aliases) {
	    int	i = 0 ; /* used-afterwards */
	    for (i = 0 ; h_aliases[i] ; i += 1) {
	        sz += (lenstr(h_aliases[i]) + 1) ;
	    } /* end for */
	    sz += ((i+1)*szof(cchar *)) ;
	} /* end if (name-alias list) */
	if (h_addr_list) {
	    cint	asz = h_length ;
	    int		i = 0 ; /* used-afterwards */
	    for (i = 0 ; h_addr_list[i] ; i += 1) {
	        sz += (asz + 1) ;
	    } /* end for */
	    sz += ((i + 1) * szof(cchar *)) ;
	} /* end if (addr-alias list) */
	rs = iceil(sz,szof(cchar *)) ;
	return rs ;
} /* end subroutine (ucentho::size) */

int ucentho::getent(char *hobuf,int holen) noex {
	return uc_gethoent(this,hobuf,holen) ;
} /* end method */

int ucentho::getnam(char *hobuf,int holen,cchar *name) noex {
	return uc_gethonam(this,hobuf,holen,name) ;
} /* end method */

int ucentho::getadd(char *hobuf,int holen,int af,cvoid *ap,int al) noex {
	return uc_gethoadd(this,hobuf,holen,af,ap,al) ;
} /* end method */


/* local subroutines */

local int ucentho_parseaddr(ucentho *hep,SI *sip,cchar *sp,int sl) noex {
	cint		alen = inetxaddrlen ;
	int		rs ;
	char		abuf[inetxaddrlen+1] ;
	if ((rs = inetpton(abuf,alen,0,sp,sl)) >= 0) {
	    cint	addrl = getaflen(rs) ;
	    hep->h_addrtype = rs ;	/* address-type (v4 or v6) */
	    hep->h_length = addrl ;
	    if (cchar *sap{} ; (rs = sip->buf(abuf,addrl,&sap)) >= 0) {
	        cint	n = 1 ;		/* one address to store */
	        if (void **vpp{} ; (rs = sip->ptab(n,&vpp)) >= 0) {
		    char	**bpp = charpp(vpp) ;
		    hep->h_addr_list = charpp(vpp) ;
		    bpp[0] = cast_const<charp>(sap) ;
		    bpp[1] = nullptr ;
	        } /* end if (storeitem_ptab) */
	    } /* end if (storeitem_buf) */
	} /* end if (inetpton) */
	return rs ;
} /* end subroutine (ucentho_parseaddr) */

local int ucentho_parsestrs(ucentho *prp,SI *sip,cchar *sp,int sl) noex {
	int		rs ;
	int		rs1 ;
	if (vechand u ; (rs = u.start(8,0)) >= 0) {
	    if ((rs = si_loadnames(sip,&u,sp,sl)) > 0) {
	        cint	n = rs ;
	        if (void **ptab{} ; (rs = sip->ptab(n,&ptab)) >= 0) {
		    int		i ; /* used-afterwards */
	            void	*vp{} ;
	            prp->h_aliases = charpp(ptab) ;
		    for (i = 0 ; u.get(i,&vp) >= 0 ; i += 1) {
	                prp->h_aliases[i] = charp(vp) ;
	            } /* end for */
	            prp->h_aliases[i] = nullptr ;
	        } /* end if (storeitem-ptab) */
	    } else {
	        prp->h_aliases = nullptr ;
	    } /* end */
	    rs1 = u.finish ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (vechand) */
	return rs ;
} /* end subroutine (ucentho_parsestrs) */

local int ucentho_formataddr(ucentho *hep,sbuf *sbp) noex {
	cint		af = hep->h_addrtype ;
	cint		plen = astrlen ;
	int		rs ;
	char		pbuf[astrlen+1] ;
	cvoid		*binaddr = voidp(hep->h_addr_list[0]) ;
	if ((rs = inetntop(pbuf,plen,af,binaddr)) >= 0) {
	    rs = sbp->strw(pbuf,rs) ;
	} /* end */
	return rs ;
} /* end subroutine (ucentho_formataddr) */

local int ucentho_formatname(ucentho *hep,sbuf *sbp) noex {
	cint		clen = 16 ; /* <- spacing (arbitrary) */
	int		rs ;
	if ((rs = sbp->getlen) >= 0) {
	    cint	idx = rs ;
	    cint	nb = (idx >= clen) ? 1 : (clen - idx) ;
	    if ((rs = sbp->blanks(nb)) >= 0) {
		rs = sbp->str(hep->h_name) ;
	    } /* end */
	} /* end if */
	return rs ;
} /* end subroutine (ucentho_formatname) */

local inline int getaflen(int af) noex {
	int	aflen = 0 ;
	switch (af) {
	case AF_INET4:
	    aflen = inet4addrlen ;
	    break ;
	case AF_INET6:
	    aflen = inet6addrlen ;
	    break ;
	} /* end switch */
	return aflen ;
} /* end subroutine (getaflen) */

[[maybe_unused]]
local inline int lenptrarr(cvoidp *a) noex {
    	int	n = -1 ;
	if (a) {
	    for (n = 0 ; a[n] ; n += 1) ;
	} /* end if (non-null) */
	return n ;
} /* end subroutine (lenptrarr) */


