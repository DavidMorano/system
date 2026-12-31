/* envs_prime SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* environment-variable list container */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-12-01, David A­D­ Morano
	Module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Object:
	envs

	Descrption:
	This object just provides a hash list of environment-like
	variables (with a key and an associated value).

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<nulstr.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<hdb.h>			/* LIBUC */
#include	<vecstr.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */

#include	"envs.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |emclear(3u)| + |lenstr(3u)| */

/* local defines */

#define	ENVS_DB			hdb
#define	ENVS_ENT		envs_ent
#define	ENVS_DEFENTS		10

#define	ENVS_DBSTART(op,n,hash,cmp)	hdb_start((op),(n),1,(hash),(cmp))
#define	ENVS_DBSTORE(op,k,v)		hdb_store((op),(k),(v))
#define	ENVS_DBGETREC(op,cp,kp,vp)	hdb_curget((op),(cp),(kp),(vp))
#define	ENVS_DBNEXT(op,cp)		hdb_curnext((op),(cp))
#define	ENVS_DBENUM(op,cp,kp,vp)	hdb_curenum((op),(cp),(kp),(vp))
#define	ENVS_DBCURBEGIN(op,cp)		hdb_curbeg((op),(cp))
#define	ENVS_DBCUREND(op,cp)		hdb_curend((op),(cp))
#define	ENVS_DBFETCH(op,k,cp,vp)	hdb_fetch((op),(k),(cp),(vp))
#define	ENVS_DBCOUNT(op)		hdb_count((op))
#define	ENVS_DBFINISH(op)		hdb_finish((op))

#define	ENVS_DBDAT			hdb_dat
#define	ENVS_DBCUR			hdb_cur


/* imported namespaces */

using libuc::libmem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */

struct envs_ent {
	cchar		*kp ;
	int		kl ;
	vecstr		elist ;
} ; /* end struct */

typedef envs_ent	*entp ;


/* forward references */

local int envs_ctor(envs *op) noex {
    	cnothrow	nt{} ;
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = SR_NOMEM ;
	    op->magval = 0 ;
	    if (hdb *p = new(nt) hdb) ylikely {
		op->varp = p ;
		rs = SR_OK ;
	    } /* end if (new-hdb) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (envs_ctor) */

local int envs_dtor(envs *op) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = SR_OK ;
	    if (op->varp) ylikely {
		delete op->varp ;
		op->varp = nullptr ;
	    } /* end if (delete) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (envs_dtor) */

template<typename ... Args>
local inline int envs_magic(envs *op,Args ... args) noex {
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = (op->magval == ENVS_MAGIC) ? SR_OK : SR_NOTOPEN ;
	} /* end */
	return rs ;
} /* end subroutine (envs_magic) */

local int	entry_start(envs_ent *,cchar *,cchar *,int,cchar **) noex ;
local int	entry_count(envs_ent *) noex ;
local int	entry_set(envs_ent *,cchar *,int) noex ;
local int	entry_append(envs_ent *,cchar *,int) noex ;
local int	entry_get(envs_ent *,int,cchar **) noex ;
local int	entry_substr(envs_ent *,cchar *,int) noex ;
local int	entry_finish(envs_ent *) noex ;


/* local variables */


/* exported variables */


/* exported subroutines */

int envs_start(envs *op,int ne) noex {
	cnullptr	np{} ;
	int		rs ;
	if ((rs = envs_ctor(op)) >= 0) ylikely {
	    if ((rs = ENVS_DBSTART(op->varp,ne,np,np)) >= 0) ylikely {
		op->magval = ENVS_MAGIC ;
	    } /* end */
	    if (rs < 0) {
		envs_dtor(op) ;
	    } /* end if (error) */
	} /* end if (envs_ctor) */
	return rs ;
} /* end subroutine (envs_start) */

int envs_finish(envs *op) noex {
	int		rs ;
	int		rs1 ;
	if ((rs = envs_magic(op)) >= 0) ylikely {
	    ENVS_DBCUR		cur ;
	    ENVS_DBDAT		key ;
	    ENVS_DBDAT		val ;
	    ENVS_DBCURBEGIN(op->varp,&cur) ;
	    while (ENVS_DBENUM(op->varp,&cur,&key,&val) >= 0) {
	        ENVS_ENT	*ep = (ENVS_ENT *) val.buf ;
		if (ep) {
		    {
			rs1 = entry_finish(ep) ;
			if (rs >= 0) rs = rs1 ;
		    } /* end */
		    {
			rs1 = libmem.free(ep) ;
			if (rs >= 0) rs = rs1 ;
		    } /* end if (memory-release) */
		}
	    } /* end while */
	    {
	        rs1 = ENVS_DBCUREND(op->varp,&cur) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    if (op->varp) {
		rs1 = ENVS_DBFINISH(op->varp) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    {
		rs1 = envs_dtor(op) ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	    op->magval = 0 ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (envs_finish) */

int envs_store(envs *op,cchar *kp,int fa,cchar *vp,int vl) noex {
	int		rs ;
	if ((rs = envs_magic(op,kp,vp)) >= 0) ylikely {
	    ENVS_DBDAT	key ;
	    ENVS_DBDAT	val{} ;
	    ENVS_ENT	*ep{} ;
	    key.buf = kp ;
	    key.len = lenstr(kp) ;
	    val.buf = nullptr ;
	    val.len = -1 ;
	    if ((rs = ENVS_DBFETCH(op->varp,key,nullptr,&val)) >= 0) {
	        ep = (ENVS_ENT *) val.buf ;
	        if (fa) {
		    rs = entry_append(ep,vp,vl) ;
	        } else {
		    rs = entry_set(ep,vp,vl) ;
	        } /* end */
	    } else if (rs == SR_NOTFOUND) {
	        cint	esz = szof(ENVS_ENT) ;
	        if ((rs = libmem.mall(esz,&ep)) >= 0) ylikely {
	            int		knl ;
	            cchar	*knp ;
		    if ((rs = entry_start(ep,kp,vp,vl,&knp)) >= 0) ylikely {
		        knl = rs ;
		        key.buf = knp ;
		        key.len = knl ;
		        val.buf = ep ;
		        val.len = szof(ENVS_ENT) ;
		        rs = ENVS_DBSTORE(op->varp,key,val) ;
		        if (rs < 0) {
			    entry_finish(ep) ;
		        } /* end if (error) */
		    } /* end if (entry_start) */
		    if (rs < 0) {
		        libmem.free(ep) ;
		    } /* end if (error) */
	        } /* end if (allocated entry) */
	    } /* end if */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (envs_add) */

int envs_count(envs *op) noex {
	int		rs ;
	if ((rs = envs_magic(op)) >= 0) ylikely {
	    rs = ENVS_DBCOUNT(op->varp) ;
	} /* end */
	return rs ;
} /* end subroutine (envs_count) */

int envs_present(envs *op,cchar *kp,int kl) noex {
    	cnullptr	np{} ;
	int		rs ;
	if ((rs = envs_magic(op,kp)) >= 0) ylikely {
	    ENVS_DBDAT	key ;
	    ENVS_DBDAT	val{} ;
	    if (kl < 0) kl = lenstr(kp) ;
	    key.buf = kp ;
	    key.len = kl ;
	    if ((rs = ENVS_DBFETCH(op->varp,key,np,&val)) >= 0) ylikely {
	        ENVS_ENT	*ep = (ENVS_ENT *) val.buf ;
	        rs = entry_count(ep) ;
	    } /* end */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (envs_present) */

int envs_substr(envs *op,cchar *kp,int kl,cchar *sp,int sl) noex {
    	cnullptr	np{} ;
	int		rs ;
	if ((rs = envs_magic(op,kp,sp)) >= 0) ylikely {
	    hdb		*vlp = op->varp ;
	    ENVS_DBDAT	key ;
	    ENVS_DBDAT	val{} ;
	    if (kl < 0) kl = lenstr(kp) ;
	    if (sl < 0) sl = lenstr(sp) ;
	    key.buf = kp ;
	    key.len = kl ;
	    if ((rs = ENVS_DBFETCH(vlp,key,np,&val)) >= 0) ylikely {
	        ENVS_ENT	*ep = (ENVS_ENT *) val.buf ;
	        rs = entry_substr(ep,sp,sl) ;
	    } /* end */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (envs_substr) */

int envs_curbegin(envs *op,ENVS_CUR *curp) noex {
	int		rs ;
	if ((rs = envs_magic(op,curp)) >= 0) ylikely {
	    cint	osz = szof(hdb_cur) ;
	    curp->i = -1 ;
	    if (void *vp ; (rs = libmem.mall(osz,&vp)) >= 0) ylikely {
	        hdb_cur		*ocp = (hdb_cur *) vp ;
		curp->curp = ocp ;
	        rs = ENVS_DBCURBEGIN(op->varp,ocp) ;
		if (rs < 0) {
		    libmem.free(curp->curp) ;
		    curp->curp = nullptr ;
		} /* end if (error) */
	    } /* end if (m-a) */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (envs_curbegin) */

int envs_curend(envs *op,ENVS_CUR *curp) noex {
	int		rs ;
	int		rs1 ;
	if ((rs = envs_magic(op,curp)) >= 0) ylikely {
	    {
	        rs1 = ENVS_DBCUREND(op->varp,curp->curp) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    if (curp->curp) {
		rs1 = libmem.free(curp->curp) ;
		if (rs >= 0) rs = rs1 ;
		curp->curp = nullptr ;
	    } /* end if (memory-release) */
	    curp->i = -1 ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (envs_curend) */

int envs_curenumkey(envs *op,ENVS_CUR *curp,cchar **kpp) noex {
	int		rs ;
	int		kl = 0 ;
	if ((rs = envs_magic(op,curp)) >= 0) ylikely {
	    ENVS_DBDAT	key, val ;
	    ENVS_DB	*dlp = op->varp ;
	    if (kpp) *kpp = nullptr ;
	    if ((rs = ENVS_DBENUM(dlp,curp->curp,&key,&val)) >= 0) ylikely {
	        cchar	*kp = charp(key.buf) ;
	        kl = lenstr(kp) ;
	        if (kpp) *kpp = kp ;
	    } /* end if */
	} /* end if (magic) */
	return (rs >= 0) ? kl : rs ;
} /* end subroutine (envs_curenumkey) */

int envs_curenum(envs *op,ENVS_CUR *curp,cchar **kpp,cchar **vpp) noex {
	int		rs ;
	int		kl = 0 ;
	if ((rs = envs_magic(op,curp)) >= 0) ylikely {
	    ENVS_DBDAT	key{} ;
	    ENVS_DBDAT	val{} ;
	    ENVS_ENT	*ep ;
	    cchar	*kp ;
	    cchar	*vp{} ;
	    if (kpp) *kpp = nullptr ;
	    if (vpp) *vpp = nullptr ;
	    while (rs >= 0) {
	       int	i ;
	       if (curp->i < 0) {
	            rs = ENVS_DBNEXT(op->varp,curp->curp) ;
	        }
	        if (rs >= 0) {
	            rs = ENVS_DBGETREC(op->varp,curp->curp,&key,&val) ;
	        }
	        if (rs < 0) break ;
	        kp = charp(key.buf) ;
	        kl = lenstr(kp) ;
	        if (kpp) *kpp = kp ;
	        ep = (ENVS_ENT *) val.buf ;
	        i = (curp->i >= 0) ? (curp->i + 1) : 0 ;
	        if ((rs = entry_get(ep,i,&vp)) >= 0) {
		    curp->i = i ;
		    if (vpp) *vpp = vp ;
		    break ;
	        } else if (rs == SR_NOTFOUND) {
		    curp->i = -1 ;
	        } /* end if */
	    } /* end while */
	} /* end if (magic) */
	return (rs >= 0) ? kl : rs ;
} /* end subroutine (envs_curenum) */

int envs_fetch(envs *op,cc *kp,int kl,ENVS_CUR *curp,cc **rpp) noex {
    	cnullptr	np{} ;
	int		rs ;
	int		vl = 0 ;
	if ((rs = envs_magic(op,kp,curp)) >= 0) ylikely {
	    ENVS_DBDAT	key ;
	    ENVS_DBDAT	val{} ;
	    ENVS_ENT	*ep ;
	    int		i = 0 ;
	    if (kl < 0) kl = lenstr(kp) ;
	    if (rpp) *rpp = nullptr ;
	    if (curp) {
	        i = (curp->i >= 0) ? (curp->i + 1) : 0 ;
	    }
	    key.buf = kp ;
	    key.len = kl ;
	    if ((rs = ENVS_DBFETCH(op->varp,key,np,&val)) >= 0) ylikely {
	        ep = (ENVS_ENT *) val.buf ;
	        if (cchar *vp{} ; (rs = entry_get(ep,i,&vp)) >= 0) {
		    vl = rs ;
		    if (curp) curp->i = i ;
		    if (rpp) *rpp = vp ;
	        }
	    } /* end if */
	} /* end if (magic) */
	return (rs >= 0) ? vl : rs ;
} /* end subroutine (envs_fetch) */

int envs_delname(envs *op,cchar *kp,int kl) noex {
    	cnullptr	np{} ;
	int		rs ;
	if ((rs = envs_magic(op,kp)) >= 0) ylikely {
	    ENVS_DBDAT	key ;
	    ENVS_DBDAT	val{} ;
	    if (kl < 0) kl = lenstr(kp) ;
	    key.buf = kp ;
	    key.len = kl ;
	    rs = ENVS_DBFETCH(op->varp,key,np,&val) ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (envs_delname) */


/* private subroutines */

local int entry_start(ENVS_ENT *ep,cc *kp,cc *vnam,int vnlen,cc**rpp) noex {
	int		rs = SR_FAULT ;
	int		kl = 0 ;
	if (ep && kp) ylikely {
	    rs = SR_INVALID ;
	    if (kp[0]) ylikely {
	        if (cchar *cp ; (rs = libmem.strw(kp,-1,&cp)) >= 0) ylikely {
		    vecstr	*elp = &ep->elist ;
	            cint	vn = ENVS_DEFENTS ;
	            int		vo = 0 ;
	            ep->kl = rs ;
	            ep->kp = cp ;
	            vo |= (vecstrm.compact | vecstrm.ordered) ;
	            vo |= (vecstrm.reuse) ;
	            if ((rs = elp->start(vn,vo)) >= 0) {
		        if (vnam == nullptr) vnam = (ep->kp + ep->kl) ;
		        if ((rs = elp->add(vnam,vnlen)) >= 0) {
		            kl = ep->kl ;
		            if (rpp) *rpp = ep->kp ;
		        }
		        if (rs < 0) {
		            elp->finish() ;
			} /* end if (error) */
	            } /* end if (vecstr_start) */
	            if (rs < 0) {
			void *vp = voidp(ep->kp) ;
		        libmem.free(vp) ;
		        ep->kp = nullptr ;
	            } /* end if (error) */
	        } /* end if (memory-acquire) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? kl : rs ;
} /* end subroutine (entry_start) */

local int entry_finish(ENVS_ENT *ep) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (ep) ylikely {
	    vecstr	*elp = &ep->elist ;
	    rs = SR_OK ;
	    if (ep->kp) ylikely {
		void *vp = voidp(ep->kp) ;
		rs1 = libmem.free(vp) ;
		if (rs >= 0) rs = rs1 ;
		ep->kp = nullptr ;
	    } /* end if (memory-release) */
	    if (elp) ylikely {
		rs1 = elp->finish ;
		if (rs >= 0) rs = rs1 ;
	    } /* end */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (entry_finish) */

local int entry_count(ENVS_ENT *ep) noex {
	vecstr	*elp = &ep->elist ;
	return elp->count ;
} /* end subroutine (entry_count) */

local int entry_set(ENVS_ENT *ep,cchar *vp,int vl) noex {
	vecstr		*elp = &ep->elist ;
	int		rs ;
	if ((rs = elp->delall) >= 0) ylikely {
	    rs = elp->add(vp,vl) ;
	} /* end */
	return rs ;
} /* end subroutine (entry_set) */

local int entry_append(ENVS_ENT *ep,cchar *vp,int vl) noex {
	return vecstr_add(&ep->elist,vp,vl) ;
} /* end subroutine (entry_append) */

local int entry_get(ENVS_ENT *ep,int i,cchar **rpp) noex {
	vecstr		*elp = &ep->elist ;
	int		rs ;
	int		vl = 0 ;
	if (cchar *rp ; (rs = elp->get(i,&rp)) >= 0) ylikely {
	    vl = lenstr(rp) ;
	    if (*rpp) *rpp = rp ;
	} /* end */
	return (rs >= 0) ? vl : rs ;
} /* end subroutine (entry_get) */

local int entry_substr(ENVS_ENT *ep,cchar *sp,int sl) noex {
	vecstr		*elp = &ep->elist ;
	cnullptr	np{} ;
	int		rs ;
	int		rs1 ;
	int		f = false ;
	cchar		*ss{} ;
	if (nulstr ns ; (rs = ns.start(sp,sl,&ss)) >= 0) ylikely {
	    cchar	*cp{} ;
	    for (int i = 0 ; (rs = elp->get(i,&cp)) >= 0 ; i += 1) {
		if (cp) {
		    f = (strsub(cp,ss) != np) ;
		    if (f) break ;
		}
	    } /* end for */
	    if (rs == SR_NOTFOUND) {
		rs = SR_OK ;
	    } /* end if */
	    rs1 = ns.finish ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (nulstr) */
	return (rs >= 0) ? f : rs ;
} /* end subroutine (entry_substr) */


