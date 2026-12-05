/* strstore SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* string storeage-table object */
/* version %I% last-modified %G% */

#define	CF_PREALLOC	1		/* pre-allocate a chunk */

/* revision history:

	= 1998-03-24, David A­D­ Morano
	This object module was morphed from some previous one.  I
	do not remember what the previous one was.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	strstore

	Description:
	This object module creates and manages a string storage
	object.  This object is sort of a write-only storage area
	for storing strings.  Strings cannot be deleted from the
	object once they are added (something not commonly needed
	anyway).  Since most string storage requirements do NOT
	need the ability to remove strings once they are entered,
	this object provides a nice optimized manager for handling
	that sort of situation.  

	Arguments:
	op		pointer to the STRSTORE object
	<others>

	Returns:
	>=0		the total length of the filled up strstore so far!
	<0		error (system-return)

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<algorithm>		/* C++STD |min(3c++)| + |max(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usys.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<vecobj.h>		/* LIBUC */
#include	<intceil.h>		/* LIBU */
#include	<hash.h>		/* LIBUC */
#include	<hashindex.h>		/* LIBUC */
#include	<nextpowtwo.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */

#include	"strstore.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| */

/* local defines */

#ifndef	CF_PREALLOC
#define	CF_PREALLOC	0
#endif


/* imported namespaces */

using std::min ;			/* subroutine-template */
using std::max ;			/* subroutine-template */


/* local typedefs */

extern "C" {
    typedef int (*vo_f)(vecobj *,int,void **) noex ;
} /* end extern (C) */


/* external subroutines */


/* local structures */

struct strentry {
	uint	khash ;
	uint	hi ;
	uint	si ;
} ; /* end struct */


/* forward references */

int	strstore_store		(strstore *,cchar *,int,cchar **) noex ;
int	strstore_already	(strstore *,cchar *,int) noex ;

template<typename ... Args>
local inline int strstore_ctor(strstore *op,Args ... args) noex {
	cnullptr	np{} ;
	cnothrow	nt{} ;
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = SR_NOMEM ;
	    op->magval = 0 ;
	    op->csp = nullptr ;
	    op->chsz = 0 ;
	    op->totalsz = 0 ;
	    op->c = 0 ;
	    if ((op->clp = new(nt) vechand) != np) ylikely {
	        if ((op->nlp = new(nt) vechand) != np) ylikely {
	            if ((op->lap = new(nt) lookaside) != np) ylikely {
	                if ((op->hlp = new(nt) hdb) != np) ylikely {
			    rs = SR_OK ;
	                } /* end if (new-hdb) */
		        if (rs < 0) {
		            delete op->lap ;
		            op->lap = nullptr ;
		        } /* end if (error) */
	            } /* end if (new-lookaside) */
		    if (rs < 0) {
		        delete op->nlp ;
		        op->nlp = nullptr ;
		    } /* end if (error) */
	        } /* end if (new-vechand) */
		if (rs < 0) {
		    delete op->clp ;
		    op->clp = nullptr ;
		} /* end if (error) */
	    } /* end if (new-vechand) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (strstore_ctor) */

local int strstore_dtor(strstore *op) noex {
	int		rs = SR_OK ;
	if (op->hlp) {
	    delete op->hlp ;
	    op->hlp = nullptr ;
	} /* end */
	if (op->lap) {
	    delete op->lap ;
	    op->lap = nullptr ;
	} /* end */
	if (op->nlp) {
	    delete op->nlp ;
	    op->nlp = nullptr ;
	} /* end */
	if (op->clp) {
	    delete op->clp ;
	    op->clp = nullptr ;
	} /* end */
	return rs ;
} /* end subroutine (strstore_dtor) */

template<typename ... Args>
local inline int strstore_magic(strstore *op,Args ... args) noex {
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = (op->magval == STRSTORE_MAGIC) ? SR_OK : SR_NOTOPEN ;
	} /* end */
	return rs ;
} /* end subroutine (strstore_magic) */

local int	strstore_chunknew	(strstore *,int) noex ;
local int	strstore_chunkfins	(strstore *) noex ;
local int	strstore_manage		(strstore *,cchar *,int,int) noex ;

local int	chunk_start		(strstore_ch *,int) noex ;
local int	chunk_adv		(strstore_ch *) noex ;
local int	chunk_finish		(strstore_ch *) noex ;


/* local variables */

constexpr bool		f_prealloc = CF_PREALLOC ;


/* local subroutines */

local inline int indexlen(int n) noex {
	return nextpowtwo(n) ;
} /* end subroutine (indexlen) */

local inline int indexsz(int il) noex {
	return ((il + 1) * 3 * szof(int)) ;
} /* end subroutine (indexsz) */


/* exported subroutines */

int strstore_start(strstore *op,int n,int csz) noex {
	cnullptr	np{} ;
	int		rs ;
	if (n < STRSTORE_STARTLEN) n = STRSTORE_STARTLEN ;
	if (csz < STRSTORE_CHUNKSIZE) csz = STRSTORE_CHUNKSIZE ;
	if ((rs = strstore_ctor(op)) >= 0) ylikely {
	    vechand	*clp = op->clp ;
	    cint	vo = vechandm.ordered ;
	    cint	nch = max((n/6),6) ;
	    op->chsz = csz ;
	    if ((rs = vechand_start(clp,nch,vo)) >= 0) ylikely {
	        if ((rs = vechand_start(op->nlp,n,vo)) >= 0) ylikely {
		    cint	isz = szof(int) ;
	            if ((rs = lookaside_start(op->lap,isz,n)) >= 0) ylikely {
		        cint	hn = ((n*3)/2) ;
	                if ((rs = hdb_start(op->hlp,hn,true,np,np)) >= 0) {
	                    op->magval = STRSTORE_MAGIC ;
			    if_constexpr (f_prealloc) {
	                        rs = strstore_chunknew(op,0) ;
	                        if (rs < 0)  {
	                            hdb_finish(op->hlp) ;
	                            op->magval = 0 ;
	                        } /* end if (error) */
			    } /* end if_constexpr (f_prealloc) */
	                } /* end if (hdb-start) */
	                if (rs < 0) {
	                    lookaside_finish(op->lap) ;
			} /* end if (error) */
	            } /* end if (lookaside_start) */
	            if (rs < 0) {
		        vechand_finish(op->nlp) ;
		    } /* end if (error) */
	        } /* end if (vechand) */
	        if (rs < 0) {
		    vechand_finish(op->clp) ;
		} /* end if (error) */
	    } /* end if (vechand) */
	    if (rs < 0) {
		strstore_dtor(op) ;
	    } /* end if (error) */
	} /* end if (strstore_ctor) */
	return rs ;
} /* end subroutine (strstore_start) */

int strstore_finish(strstore *op) noex {
	int		rs ;
	int		rs1 ;
	int		fsz = 0 ; /* return-value */
	if ((rs = strstore_magic(op)) >= 0) ylikely {
            {
                rs1 = hdb_finish(op->hlp) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
            {
                rs1 = lookaside_finish(op->lap) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
            {
                rs1 = vechand_finish(op->nlp) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
            {
                rs1 = strstore_chunkfins(op) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
            {
                rs1 = vechand_finish(op->clp) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
            {
                rs1 = strstore_dtor(op) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
	    if (rs >= 0) {
		fsz = op->totalsz ;
	    }
            op->csp = nullptr ;
            op->magval = 0 ;
	} /* end if (magic) */
	return (rs >= 0) ? fsz : rs ;
} /* end subroutine (strstore_finish) */

int strstore_add(strstore *op,cchar *sp,int sl) noex {
	return strstore_store(op,sp,sl,nullptr) ;
} /* end subroutine (strstore_add) */

int strstore_adduniq(strstore *op,cchar *sp,int sl) noex {
	cint		nrs = SR_NOTFOUND ;
	int		rs ;
	if ((rs = strstore_already(op,sp,sl)) == nrs) {
	    rs = strstore_store(op,sp,sl,nullptr) ;
	} /* end */
	return rs ;
} /* end subroutine (strstore_adduniq) */

/* returns the string-index into the storage area */
int strstore_store(strstore *op,cchar *sp,int sl,cchar **rpp) noex {
    	cnullptr	np{} ;
	int		rs ;
	int		si = 0 ; /* return-value */
	if ((rs = strstore_magic(op,sp)) >= 0) ylikely {
	    if (sl < 0) sl = lenstr(sp) ;
	    {
	        strstore_ch	*cckp = op->csp ;
		cint		amount = (sl + 1) ;
		char		*ep = nullptr ;
	        if ((cckp == np) || (amount > (cckp->csz - cckp->i))) {
	            rs = strstore_chunknew(op,amount) ;
	            cckp = op->csp ;
	        } /* end */
	        if (rs >= 0) ylikely {
		    ep = (cckp->cdata + cckp->i) ;
	            si = op->totalsz ; /* <- where it will end up */
	            strcpyw(ep,sp,sl) ;
	            if ((rs = vechand_add(op->nlp,ep)) >= 0) {
	                cint i = rs ;
	                rs = strstore_manage(op,ep,sl,si) ;
	                if (rs < 0) {
			    vechand_del(op->nlp,i) ;
			} /* end if (error) */
	            } /* end */
	        } /* end if */
	        if (rs >= 0) ylikely {
	            cckp->i += amount ;
	            cckp->c += 1 ;		/* count in chunk */
	            op->c += 1 ;		/* count in object */
	            op->totalsz += amount ;
	        } /* end if (ok) */
		if (rpp) {
		    ccharp cep = charp(ep) ;
		    *rpp = (rs >= 0) ? cep : nullptr ;
		} /* end */
	    } /* end block */
	} /* end if (magic) */
	return (rs >= 0) ? si : rs ;
} /* end subroutine (strstore_store) */

int strstore_curbeg(strstore *op,strstore_cur *curp) noex {
	int		rs ;
	if ((rs = strstore_magic(op,curp)) >= 0) ylikely {
	    curp->i = -1 ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (strstore_curbeg) */

int strstore_curend(strstore *op,strstore_cur *curp) noex {
	int		rs ;
	if ((rs = strstore_magic(op,curp)) >= 0) ylikely {
	    curp->i = -1 ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (strstore_curend) */

int strstore_curenum(strstore *op,strstore_cur *curp,cchar **rpp) noex {
	int		rs ;
	int		cl = 0 ;
	if ((rs = strstore_magic(op,curp,rpp)) >= 0) ylikely {
	        cint	val = (curp->i >= 0) ? (curp->i+1) : 0 ;
		rs = SR_NOTFOUND ;
	        if (val < op->c) ylikely {
		    if (void *vp ; (rs = vechand_get(op->nlp,val,&vp)) >= 0) {
			cchar	*cp = charp(vp) ;
	                cl = lenstr(cp) ;
	                if (rpp) *rpp = cp ;
	                curp->i = val ;
	            } /* end */
	        } /* end if */
	} /* end if (magic) */
	return (rs >= 0) ? cl : rs ;
} /* end subroutine (strstore_curenum) */

int strstore_already(strstore *op,cchar *sp,int sl) noex {
    	cnullptr	np{} ;
	int		rs ;
	int		si = 0 ;
	if ((rs = strstore_magic(op,sp)) >= 0) ylikely {
	    rs = SR_NOTOPEN ;
	    if (sl < 0) sl = lenstr(sp) ;
	        hdb_dat	key, val ;
	        key.buf = sp ;
	        key.len = sl ;
	        if ((rs = hdb_fetch(op->hlp,key,np,&val)) >= 0) {
	            int *ip = (int *) val.buf ;
	            si = *ip ;
	        } /* end if */
	} /* end if (magic) */
	return (rs >= 0) ? si : rs ;
} /* end subroutine (strstore_already) */

int strstore_count(strstore *op) noex {
	int		rs ;
	if ((rs = strstore_magic(op)) >= 0) ylikely {
	    rs = op->c ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (strstore_count) */

int strstore_size(strstore *op) noex {
	int		rs ;
	if ((rs = strstore_magic(op)) >= 0) ylikely {
	    rs = op->totalsz ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (strstore_size) */

int strstore_strsize(strstore *op) noex {
	int		rs ;
	if ((rs = strstore_magic(op)) >= 0) ylikely {
	    cint vsz = szof(int) ;
	    rs = iceil(op->totalsz,vsz) ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (strstore_strsize) */

int strstore_strmk(strstore *op,char *tabp,int tabl) noex {
	int		rs ;
	int		c = 0 ;
	if ((rs = strstore_magic(op,tabp)) >= 0) ylikely {
		cint	size = iceil(op->totalsz,szof(int)) ;
		rs = SR_OVERFLOW ;
		if (tabl >= size) ylikely {
		    vechand	*vhp = op->clp ;
		    char	*bp = tabp ;
		    void	*vp{} ;
		    rs = SR_OK ;
		    for (int i = 0 ; vechand_get(vhp,i,&vp) >= 0 ; i += 1) {
			strstore_ch	*cckp = (strstore_ch *) vp ;
	    	        if (cckp) {
	        	    if (cckp->cdata) {
	            	        c += 1 ;
	                        memcopy(bp,cckp->cdata,cckp->i) ;
	                        bp += cckp->i ;
	                    }
	    	        }
		    } /* end for */
		    while (bp < (tabp + tabl)) {
	    		*bp++ = '\0' ;
		    } /* end while */
		} /* end if (sized OK) */
	} /* end if (magic) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (strstore_strmk) */

int strstore_recsize(strstore *op) noex {
	int		rs ;
	if ((rs = strstore_magic(op)) >= 0) ylikely {
	    cint	n = (op->c + 1) ;
	    rs = (n + 1) * szof(int) ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (strstore_recsize) */

int strstore_recmk(strstore *op,int *rdata,int rsize) noex {
	int		rs ;
	int		c = 0 ;
	if ((rs = strstore_magic(op,rdata)) >= 0) ylikely {
	    cint	n = (op->c + 1) ;
	    {
		cint	sz = (n + 1) * szof(int) ;
		rs = SR_OVERFLOW ;
	        if (rsize >= sz) ylikely {
		    hdb		*hp = op->hlp ;
	            hdb_cur	cur ;
	            hdb_dat	key ;
	            hdb_dat	val ;
	            rdata[c++] = 0 ;	/* ZERO-entry is NUL-string */
	            if ((rs = hdb_curbeg(hp,&cur)) >= 0) {
	                while (hdb_curenum(hp,&cur,&key,&val) >= 0) {
	                    int	*ip = (int *) val.buf ;
	                    rdata[c++] = *ip ;
	                } /* end while (looping through strings) */
	                hdb_curend(hp,&cur) ;
	            } /* end if */
	            rdata[c] = -1 ;
	        } /* end if (valid size) */
	    } /* end block */
	} /* end if (magic) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (strstore_recmk) */

int strstore_indlen(strstore *op) noex {
	int		rs ;
	if ((rs = strstore_magic(op)) >= 0) ylikely {
	    rs = indexlen(op->c+1) ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (strstore_indlen) */

int strstore_indsize(strstore *op) noex {
	int		rs ;
	if ((rs = strstore_magic(op)) >= 0) ylikely {
	    cint il = indexlen(op->c+1) ;
	    rs = indexsz(il) ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (strstore_indsize) */

int strstore_indmk(strstore *op,int (*it)[3],int itsize,int nskip) noex {
	int		rs ;
	int		rs1 ;
	int		sc = 0 ;
	if (nskip < 0) nskip = 0 ;
	if ((rs = strstore_magic(op,it)) >= 0) ylikely {
	    cint	il = indexlen(op->c+1) ;
	    rs = SR_OVERFLOW ;
	    if (cint isz = indexsz(il) ; itsize >= isz) ylikely {
                cint	esz = szof(strentry) ;
		cint	vn = op->c ;
                cint	vo = vecobjm.compact ;
                memclear(it,isz) ;
                if (vecobj ses ; (rs = vecobj_start(&ses,esz,vn,vo)) >= 0) {
                    strentry        se ;
                    hdb             *hp = op->hlp ;
                    hdb_cur         cur ;
                    hdb_dat         key ;
                    hdb_dat         val ;
                    uint            khash, chash, nhash ;
                    int             lhi, nhi, hi, si ;
                    if ((rs = hdb_curbeg(hp,&cur)) >= 0) {
                        cauto	he = hdb_curenum ;
                        while ((rs1 = he(hp,&cur,&key,&val)) >= 0) {
                            cint    sl = key.len ;
                            int     *ip = intp(val.buf) ;
                            cchar   *sp = charp(key.buf) ;
                            si = *ip ;
                            khash = hash_elf(sp,sl) ;
                            hi = hashindex(khash,il) ;
                            if (it[hi][0] == 0) {
                                it[hi][0] = si ;
                                it[hi][1] = int(khash & INT_MAX) ;
                                it[hi][2] = 0 ;
                                sc += 1 ;
                            } else {
                                se.khash = khash ;
                                se.si = si ;
                                se.hi = hi ;
                                rs = vecobj_add(&ses,&se) ;
                            } /* end if */
                            if (rs < 0) break ;
                        } /* end while (looping through strings) */
                        if (rs1 != SR_NOTFOUND) rs = rs1 ;
                        rs1 = hdb_curend(hp,&cur) ;
                        if (rs >= 0) rs = rs1 ;
                    } /* end if (cursor) */
                    if (rs >= 0) ylikely {
                        cauto	v = vecobj_get ;
                        void	*vp{} ;
                        for (int i = 0 ; v(&ses,i,&vp) >= 0 ; i += 1) {
                            strentry        *sep = (strentry *) vp ;
                            int             c = 0 ;
                            khash = sep->khash ;
                            si = sep->si ;
                            hi = sep->hi ;
                            chash = (khash & INT_MAX) ;
                            nhash = khash ;
                            while (it[hi][0] > 0) {
                                if ((it[hi][1] & INT_MAX) == chash) break ;
                                it[hi][1] |= (~ INT_MAX) ;
                                nhash = hash_again(nhash,c,nskip) ;
                                hi = hashindex(nhash,il) ;
                                c += 1 ;
                            } /* end while */
                            sc += c ;
                            if (it[hi][0] > 0) {
                                lhi = hi ;
                                while ((nhi = it[lhi][2]) > 0) {
                                    lhi = nhi ;
                                } /* end while */
                                hi = hashindex((lhi + 1),il) ;
                                while (it[hi][0] > 0) {
                                    hi = hashindex((hi + 1),il) ;
                                } /* end while */
                                it[lhi][2] = hi ;
                            } /* end while */
                            it[hi][0] = si ;
                            it[hi][1] = chash ;
                            it[hi][2] = 0 ;
                        } /* end for */
                        it[il][0] = -1 ;
                        it[il][1] = 0 ;
                        it[il][2] = 0 ;
                        if (sc < 0) sc = 0 ;
                    } /* end if */
                    rs1 = vecobj_finish(&ses) ;
                    if (rs >= 0) rs = rs1 ;
                } /* end if (vecobj) */
	    } /* end if (size OK) */
	} /* end if (magic) */
	return (rs >= 0) ? sc : rs ;
} /* end subroutine (strstore_indmk) */


/* private subroutines */

local int strstore_chunknew(strstore *op,int amount) noex {
	cint		csize = szof(strstore_ch) ;
	int		rs ;
	if (op->chsz > amount) amount = op->chsz ;
	if (void *vp ; (rs = lm_mall(csize,&vp)) >= 0) ylikely {
	    strstore_ch		*cep = (strstore_ch *) vp ;
	    if ((rs = chunk_start(cep,(amount + 1))) >= 0) ylikely {
	        if ((rs = vechand_add(op->clp,cep)) >= 0) ylikely {
	    	    op->csp = cep ;
	            if (op->totalsz == 0) {
	                chunk_adv(cep) ;
	                op->totalsz = 1 ;
		    }
		} /* end if (vechand_add) */
		if (rs < 0) {
		    chunk_finish(cep) ;
		} /* end if (error) */
	    } /* end if (chunk_start) */
	    if (rs < 0) {
	        lm_free(cep) ;
	    } /* end if (error */
	} /* end if (memory-acquire) */
	return rs ;
} /* end subroutine (strstore_chunknew) */

local int strstore_chunkfins(strstore *op) noex {
	vechand		*clp = op->clp ;
	int		rs = SR_OK ;
	int		rs1 ;
	void		*vp{} ;
	for (int i = 0 ; vechand_get(clp,i,&vp) >= 0 ; i += 1) {
	    if (vp) {
	        strstore_ch	*cckp = (strstore_ch *) vp ;
		{
	            rs1 = chunk_finish(cckp) ;
	            if (rs >= 0) rs = rs1 ;
		} /* end */
		{
	            rs1 = lm_free(cckp) ;
	            if (rs >= 0) rs = rs1 ;
		} /* end if (memory-release) */
	    } /* end */
	} /* end for */
	return rs ;
} /* end subroutine (strstore_chunkfins) */

local int strstore_manage(strstore *op,cchar *kp,int kl,int si) noex {
	int		rs ;
	if (int *ip{} ; (rs = lookaside_get(op->lap,&ip)) >= 0) ylikely {
	    hdb_dat	key ;
	    hdb_dat	val ;
	    *ip = si ;
	    key.buf = kp ;
	    key.len = kl ;
	    val.buf = ip ;
	    val.len = szof(int *) ;
	    rs = hdb_store(op->hlp,key,val) ;
	    if (rs < 0) {
	        lookaside_release(op->lap,ip) ;
	    } /* end if (error) */
	} /* end if (lookaside_get) */
	return rs ;
} /* end subroutine (strstore_manage) */

local int chunk_start(strstore_ch *cnp,int csz) noex {
	int		rs = SR_INVALID ;
	memclear(cnp) ;
	if (csz > 0) {
	    cnp->csz = csz ;
	    rs = lm_mall(csz,&cnp->cdata) ;
	} /* end */
	return rs ;
} /* end subroutine (chunk_start) */

local int chunk_adv(strstore_ch *cnp) noex {
	cnp->cdata[0] = '\0' ;
	cnp->i += 1 ;
	return SR_OK ;
} /* end subroutine (chunk_adv) */

local int chunk_finish(strstore_ch *cnp) noex {
	int		rs = SR_OK ;
	int		rs1 ;
	if (cnp->cdata) {
	    rs1 = lm_free(cnp->cdata) ;
	    if (rs >= 0) rs = rs1 ;
	    cnp->cdata = nullptr ;
	} /* end if (memory-release) */
	cnp->csz = 0 ;
	cnp->i = 0 ;
	cnp->c = 0 ;
	return rs ;
} /* end subroutine (chunk_finish) */


