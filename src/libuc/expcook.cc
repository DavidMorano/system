/* expcook SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* Expand-Cookie - creates the substitution variables for cookie escapes */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

/* revision history:

	= 1998-09-01, David A­D­ Morano
	This object module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Object:
	expcook

	Description:
	This little object is used to set up the substitution
	variables and to do the substitution expansions for string
	buffers with cookie escapes in it.

	Notes:
	The left brace character is HEX '\x7b', the right brace
	character is HEX '\x7d'.  Deal with it!

	Cookies take the form:
	%<keychr>
	%{<keychr>}
	%{<keystr>}

	Where:
	<keychr>	is the key to look-up
	<keystr>	is the key to look-up

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<new>			/* C++STD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<hdbstr.h>		/* LIBUC */
#include	<sbuf.h>		/* LIBUC */
#include	<buffer.h>		/* LIBUC */
#include	<snwcpy.h>		/* LIBUC */
#include	<strn.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */
#include	<dprint.hh>		/* LIBU |DPRINTF(3u)| */

#include	"expcook.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */

#define	EX	expcook

#ifndef	CF_DEBUG
#define	CF_DEBUG	1		/* debugging */
#endif


/* imported namespaces */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local inline int expcook_ctor(EX *op) noex {
	cnullptr	np{} ;
	cnothrow	nt{} ;
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = SR_NOMEM ;
	    op->magval = 0 ;
	    if ((op->hlp = new(nt) hdbstr) != np) ylikely {
		rs = SR_OK ;
	    } /* end if (new-hdbstr) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (expcook_ctor) */

local int expcook_dtor(EX *op) noex {
	int		rs = SR_OK ;
	if (op->hlp) ylikely {
	    delete op->hlp ;
	    op->hlp = nullptr ;
	} /* end if (delete) */
	return rs ;
} /* end subroutine (expcook_dtor) */

template<typename ... Args>
local inline int expcook_magic(EX *op,Args ... args) noex {
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = (op->magval == EXPCOOK_MAGIC) ? SR_OK : SR_NOTOPEN ;
	} /* end */
	return rs ;
} /* end subroutine (expcook_magic) */

local int	expcook_prockey(EX *,int,buffer *,cchar *,int) noex ;
local int	buffer_keydef(buffer *,int,cchar *,int) noex ;
local int	mkcomp(char *,int,cchar *,int,cchar *,int) noex ;


/* local variables */

cbool		f_debug		= CF_DEBUG ;


/* exported variables */


/* exported subroutines */

int expcook_start(EX *op) noex {
	int		rs ;
	if ((rs = expcook_ctor(op)) >= 0) ylikely {
	    hdbstr	*slp = op->hlp ;
	    cint	ne = 10 ;
	    op->magval = 0 ;
	    if ((rs = slp->start(ne)) >= 0) ylikely {
	        op->magval = EXPCOOK_MAGIC ;
	    } /* end */
	    if (rs < 0) {
		expcook_dtor(op) ;
	    } /* end if (error) */
	} /* end if (expcook_ctor) */
	return rs ;
} /* end subroutine (expcook_start) */

int expcook_finish(EX *op) noex {
	int		rs ;
	int		rs1 ;
	if ((rs = expcook_magic(op)) >= 0) ylikely {
	    if (hdbstr	*slp = op->hlp ; op->hlp) ylikely {
		rs1 = slp->finish ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    {
		rs1 = expcook_dtor(op) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    op->magval = 0 ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (expcook_finish) */

int expcook_add(EX *op,cchar *kbuf,cchar *vbuf,int vlen) noex {
	int		rs ;
	DPRINTF("ent\n") ;
	if ((rs = expcook_magic(op,kbuf)) >= 0) ylikely {
	    hdbstr	*slp = op->hlp ;
	    cint	kl = lenstr(kbuf) ;
	    if ((rs = slp->have(kbuf,kl)) > 0) {
	        rs = slp->delkey(kbuf,kl) ;
	    } else if (rs == SR_NOTFOUND) { /* <- not-needed */
	        rs = SR_OK ;
	    } /* end */
	    if ((rs >= 0) && vbuf) {
	        rs = slp->add(kbuf,kl,vbuf,vlen) ;
	    } /* end */
	} /* end if (magic) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (expcook_add) */

int expcook_curbeg(EX *op,expcook_cur *curp) noex {
	cnullptr	np{} ;
	cnothrow	nt{} ;
	int		rs ;
	if ((rs = expcook_magic(op,curp)) >= 0) ylikely {
	    rs = SR_NOMEM ;
	    if ((curp->clp = new(nt) hdbstr_cur) != np) ylikely {
	        hdbstr	*slp = op->hlp ;
	        rs = slp->curbeg(curp->clp) ;
		if (rs < 0) {
		    delete curp->clp ;
		    curp->clp = nullptr ;
		} /* end if (error) */
	    } /* end if (new-hdbstr) */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (expcook_curbeg) */

int expcook_curend(EX *op,expcook_cur *curp) noex {
	int		rs ;
	int		rs1 ;
	if ((rs = expcook_magic(op,curp)) >= 0) ylikely {
	    {
	        hdbstr	*slp = op->hlp ;
	        rs1 = slp->curend(curp->clp) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    if (curp->clp) {
		delete curp->clp ;
		curp->clp = nullptr ;
	    } /* end */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (expcook_curend) */

int expcook_curenum(EX *op,expcook_cur *curp,char *rbuf,int rlen) noex {
	int		rs ;
	int		bl = 0 ;
	if ((rs = expcook_magic(op,curp,rbuf)) >= 0) ylikely {
	    hdbstr	*slp = op->hlp ;
	    int		vl{} ;
	    cchar	*kp{} ;
	    cchar	*vp{} ;
	    if ((rs = slp->curenum(curp->clp,&kp,&vp,&vl)) >= 0) ylikely {
	        cint	kl = rs ;
	        rs = mkcomp(rbuf,rlen,kp,kl,vp,vl) ;
	        bl = rs ;
	    } /* end if */
	} /* end if (magic) */
	return (rs >= 0) ? bl : rs ;
} /* end subroutine (expcook_curenum) */

int expcook_findkey(EX *op,cchar *kp,int kl,cchar **rpp) noex {
	int		rs ;
	if ((rs = expcook_magic(op,kp,rpp)) >= 0) ylikely {
	    hdbstr	*slp = op->hlp ;
	    rs = slp->getval(kp,kl,rpp) ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (expcook_findkey) */

int expcook_delkey(EX *op,cchar *key) noex {
	int		rs ;
	if ((rs = expcook_magic(op,key)) >= 0) {
	    hdbstr	*slp = op->hlp ;
	    rs = slp->delkey(key,-1) ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (expcook_delkey) */

int expcook_exp(EX *op,int wch,char *rbuf,int rlen,cchar *sp,int sl) noex {
	int		rs ;
	int		rs1 ;
	int		bl = 0 ; /* return-value */
	DPRINTF("ent\n") ;
	if ((rs = expcook_magic(op,rbuf,sp)) >= 0) ylikely {
	    if (sl < 0) sl = lenstr(sp) ;
	    rbuf[0] = eos ;
	    if (rlen > 0) {
	        if (buffer bo ; (rs = bo.start(rlen)) >= 0) ylikely {
	            if ((rs = expcook_expbuf(op,wch,&bo,sp,sl)) >= 0) ylikely {
	                bl = rs ;
		        if (cchar *bp{} ; (rs = bo.get(&bp)) >= 0) {
	                    if (bp) {
	                        rs = snwcpy(rbuf,rlen,bp,bl) ;
			    }
	                } /* end if (get) */
	            } /* end if (expcook_expbuf) */
	            rs1 = bo.finish ;
		    if (rs >= 0) rs = rs1 ;
	        } /* end if (buffer) */
	    } else {
	        rs = SR_OVERFLOW ;
	    } /* end */
	} /* end if (magic) */
	DPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? bl : rs ;
} /* end subroutine (expcook_exp) */

int expcook_expbuf(EX *op,int wch,buffer *bufp,cchar *sp,int sl) noex {
    	cnullptr	np{} ;
	int		rs ;
	int		len = 0 ;
	DPRINTF("ent\n") ;
	if ((rs = expcook_magic(op,bufp,sp)) >= 0) ylikely {
	    cint	sch = '%' ;
	    cchar	*ss = "{}" ;
	    if (sl < 0) sl = lenstr(sp) ;
	    for (cchar *tp ; (tp = strnchr(sp,sl,sch)) != np ; ) ylikely {
		cint tl = intconv(tp - sp) ;
	        if ((rs = bufp->strw(sp,tl)) >= 0) {
	            int		kl = -1 ;
	            cchar	*kp = nullptr ;
		    len += rs ;
	            sl -= intconv((tp + 1) - sp) ;
	            sp = (tp + 1) ;
	            if (sl > 0) {
	                if (sp[0] == sch) {
	                    rs = bufp->chr(sch) ;
		  	    len += rs ;
	                    sl -= 1 ;
	                    sp += 1 ;
	                } else if (sp[0] == ss[0]) {
	                    sl -= 1 ;
	                    sp += 1 ;
	                    if ((tp = strnchr(sp,sl,ss[1])) != np) {
	                        kp = sp ;
	                        kl = intconv(tp - sp) ;
	                        sl -= intconv((tp + 1) - sp) ;
	                        sp = (tp + 1) ;
	                    } else {
	                        kp = sp ;
	                        kl = 0 ;
	                        sl -= intconv((tp + 1) - sp) ;
	                        sp = (tp + 1) ;
	                    } /* end if */
	                } else {
	                    kp = sp ;
	                    kl = 1 ;
	                    sl -= 1 ;
	                    sp += 1 ;
	                } /* end if (extracting the key) */
	            } else {
		        kp = sp ;
		        kl = 0 ;
		    } /* end */
	            if ((rs >= 0) && kp) {
		        rs = expcook_prockey(op,wch,bufp,kp,kl) ;
		        len += rs ;
		    } /* end */
	        } /* end if (buf-add leading part) */
	        if (rs < 0) break ;
	    } /* end for (expanding) */
	    /* copy over any remainder (trailing part) */
	    if ((rs >= 0) && (sl > 0)) {
	        rs = bufp->strw(sp,sl) ;
	        len += rs ;
	    } /* end */
	} /* end if (magic) */
	DPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (expcook_expbuf) */


/* private subroutines */

local int expcook_prockey(EX *op,int wch,buffer *bufp,cchar *kp,int kl) noex {
	int		rs = SR_NOTFOUND ;
	int		len = 0 ; /* return-value */
	if (kl < 0) kl = lenstr(kp) ;
	if (kl > 0) ylikely {
	    hdbstr	*slp = op->hlp ;
	    if (cchar *vap{} ; (rs = slp->getval(kp,kl,&vap)) >= 0) {
	        cint val = rs ;
	        if (val > 0) {
	            rs = bufp->strw(vap,val) ;
		    len += rs ;
	        } /* end */
	    } else if (rs == SR_NOTFOUND) {
	        if (wch > 0) {
		    rs = buffer_keydef(bufp,wch,kp,kl) ;
		    len += rs ;
		} else if (wch == 0) {
		    rs = SR_OK ;
		} /* end */
	    } /* end if (specified delimiter) */
	} /* end if (non-zero key) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (expcook_prockey) */

local int buffer_keydef(buffer *bufp,int wch,cchar *kp,int kl) noex {
	int		rs ;
	int		len = 0 ;
	if ((rs = bufp->chr(wch)) >= 0) ylikely {
	    len = rs ;
	    if ((rs = bufp->strw(kp,kl)) >= 0) ylikely {
		len += rs ;
	        rs = bufp->chr(wch) ;
		len += rs ;
	    } /* end if */
	} /* end if */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (buffer_keydef) */

local int mkcomp(char *rp,int rl,cchar *kp,int kl,cchar *vp,int vl) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (rp && kp) ylikely {
	    if (sbuf b ; (rs = b.start(rp,rl)) >= 0) ylikely {
	        {
	            if (rs >= 0) rs = b.strw(kp,kl) ;
	            if (rs >= 0) rs = b.chr('=') ;
	            if (vp) {
		        if (rs >= 0) rs = b.strw(vp,vl) ;
		    }
	        } /* end block */
	        rs1 = b.finish ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (sbuf) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (mkcomp) */

int expcook::add(cchar *kbuf,cchar *vbuf,int vlen) noex {
	return expcook_add(this,kbuf,vbuf,vlen) ;
} /* end method */

int expcook::curbeg(expcook_cur *curp) noex {
	return expcook_curbeg(this,curp) ;
} /* end method */

int expcook::curend(expcook_cur *curp) noex {
	return expcook_curend(this,curp) ;
} /* end method */

int expcook::curenum(expcook_cur *curp,char *rbuf,int rlen) noex {
	return expcook_curenum(this,curp,rbuf,rlen) ;
} /* end method */

int expcook::findkey(cchar *kp,int kl,cchar **rpp) noex {
	return expcook_findkey(this,kp,kl,rpp) ;
} /* end method */

int expcook::delkey(cchar *key) noex {
	return expcook_delkey(this,key) ;
} /* end method */

int expcook::exp(int wch,char *rbuf,int rlen,cchar *sp,int sl) noex {
	return expcook_exp(this,wch,rbuf,rlen,sp,sl) ;
} /* end method */

int expcook::expbuf(int wch,buffer *bufp,cchar *sp,int sl) noex {
	return expcook_expbuf(this,wch,bufp,sp,sl) ;
} /* end method */

void expcook::dtor() noex {
	if (cint rs = finish ; rs < 0) {
	    ulogerror("expcook",rs,"fini-finish") ;
	} /* end */
} /* end method (expcook::dtor) */

expcook_co::operator int () noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case expcookmem_start:
	        rs = expcook_start(op) ;
	        break ;
	    case expcookmem_finish:
	        rs = expcook_finish(op) ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (expcook_co::operator) */


