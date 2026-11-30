/* vecitem SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* vector-item operations */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-12-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	vecitem

	Description:
	These routines are used when the caller wants to store a
	COPY of the passed element data into a vector.  These
	routines will copy and store the copied data in the list.
	The advantage is that the caller does not have to keep the
	orginal data around in order for the list data to be accessed
	later.  Element data (unlike string data) can contain NUL
	characters-bytes.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */

#include	"vecitem.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |lenstr(3u)| + |memcopy(3u)| */

/* local defines */


/* imported namespaces */

using libuc::libmem ;			/* variable */


/* local typedefs */

extern "C" {
    typedef vecitem_cmpf	cmpf ;
} /* end extern (C) */

typedef vecitem_cur	cur ;

#ifndef	TYPEDEF_CADDRP
#define	TYPEDEF_CADDRP
typedef caddr__t *	caddrp ;
#endif /* TYPEDEF_CADDRP */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct fetchargs {
	cvoid		*cep ;
	cur		*curp ;
	cmpf		cf ;
	void		**rpp ;
	void operator () (cvoid *acep,cur *acurp,cmpf f,void **arpp) noex {
	    cep = acep ;
	    curp = acurp ;
	    cf = f ;
	    rpp = arpp ;
	} ;
   } ; /* end struct (fetchargs) */
} /* end namespace */


/* forward references */

local int	vecitem_setopts(vecitem *,int) noex ;
local int	vecitem_extend(vecitem *) noex ;
local int	vecitem_iget(vecitem *,int,void **) noex ;
local int	vecitem_fetchbeg(vecitem *,fetchargs *) noex ;
local int	vecitem_fetchcont(vecitem *,fetchargs *) noex ;

consteval cur mkcurdef() noex {
	cur	c{} ;
	c.c = 0 ;
	c.i = -1 ;
	return c ;
} /* end subroutine (mkcurdef) */


/* local variables */

constexpr cur		curdef = mkcurdef() ;


/* exported variables */

constexpr vecitemms	vecitemm ;


/* exported subroutines */

int vecitem_start(vecitem *op,int vn,int opts) noex {
	VECITEM		*hop = op ;
	int		rs = SR_FAULT ;
	if (vn < 0) vn = VECITEM_DEFENTS ;
	if (op) ylikely {
	    memclear(hop) ;	/* <- potentially dangerous if type changes */
	    if ((rs = vecitem_setopts(op,opts)) >= 0) ylikely {
	        cint	sz = (vn + 1) * szof(char **) ;
		if (void *vp ; (rs = libmem.mall(sz,&vp)) >= 0) {
		    op->va = (void **) vp ;
	            op->va[0] = nullptr ;
	            op->n = vn ;
	        }
	    } /* end if (vecitem_setopts) */
	} /* end if (non-null) */
	return (rs >= 0) ? vn : rs ;
} /* end subroutine (vecitem_start) */

int vecitem_finish(vecitem *op) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (op) ylikely {
	    rs = SR_OK ;
	    for (int i = 0 ; i < op->i ; i += 1) {
		void	*ep = op->va[i] ;
	        if (ep) {
	            rs1 = libmem.free(ep) ;
	            if (rs >= 0) rs = rs1 ;
		    op->va[i] = nullptr ;
	        }
	    } /* end for */
	    {
	        rs1 = libmem.free(op->va) ;
	        if (rs >= 0) rs = rs1 ;
	        op->va = nullptr ;
	    }
	    op->c = 0 ;
	    op->i = 0 ;
	    op->n = 0 ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecitem_finish) */

int vecitem_add(vecitem *op,cvoid *ep,int el) noex {
	int		rs = SR_FAULT ;
	int		i = 0 ;
	if (op && ep) ylikely {
	    bool	f_done = false ;
	    bool	f ;
	    if (el < 0) el = lenstr(charp(ep)) ;
	    if (char *bp ; (rs = libmem.mall((el+1),&bp)) >= 0) {
	        memcopy(bp,ep,el) ;
	        bp[el] = '\0' ;
	        f = (op->fl.oreuse || op->fl.oconserve) && (! op->fl.oordered) ;
	        if (f && (op->c < op->i)) {
	            i = op->fi ;
	            while ((i < op->i) && (op->va[i] != nullptr)) {
	                i += 1 ;
		    }
	            if (i < op->i) {
	                op->va[i] = bp ;
	                op->fi = (i + 1) ;
	                f_done = true ;
	            } else {
	                op->fi = i ;
		    }
	        } /* end if (possible reuse strategy) */
	        if (! f_done) {
	            if ((op->i + 1) > op->n) {
	                rs = vecitem_extend(op) ;
	            }
	            if (rs >= 0) {
	                i = op->i ;
	                op->va[(op->i)++] = bp ;
	                op->va[op->i] = nullptr ;
	            }
	        } /* end if (added elsewhere) */
	        if (rs >= 0) {
	            op->c += 1 ; /* increment list count */
	        } else {
	            if (bp != nullptr) {
	                libmem.free(bp) ;
	            }
	        }
	        op->fl.issorted = false ;
	    } /* end if (m-a) */
	} /* end if (non-null) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecitem_add) */

int vecitem_get(vecitem *op,int i,void *vrp) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = SR_NOTFOUND ;
	    if ((i >= 0) && (i < op->i)) ylikely {
		rs = SR_OK ;
	        if (vrp) {
	            void	**rpp = (void **) vrp ;
	            *rpp = (rs >= 0) ? op->va[i] : nullptr ;
	        }
	    } /* end if (valid) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecitem_get) */

int vecitem_del(vecitem *op,int i) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (op) ylikely {
	    rs = SR_INVALID ;
	    if ((i >= 0) && (i < op->i)) ylikely {
		bool	f_fi = false ;
		rs = SR_OK ;
	        if (op->va[i] != nullptr) {
	            op->c -= 1 ;		/* decrement list count */
	            rs1 = libmem.free(op->va[i]) ;
		    if (rs >= 0) rs = rs1 ;
	        } /* end if */
	        if (op->fl.ostationary) {
	            op->va[i] = nullptr ;
	            if (i == (op->i - 1)) {
	                op->i -= 1 ;
	            }
	            f_fi = true ;
	        } else if (op->fl.issorted || op->fl.oordered) {
	            if (op->fl.ocompact) {
	                op->i -= 1 ;
	                for (int j = i ; j < op->i ; j += 1) {
	                    op->va[j] = op->va[j + 1] ;
		        }
	                op->va[op->i] = nullptr ;
	            } else {
	                op->va[i] = nullptr ;
	                if (i == (op->i - 1)) {
	                    op->i -= 1 ;
		        }
	                f_fi = true ;
	            } /* end if */
	        } else {
		    cbool f = (op->fl.oswap || op->fl.ocompact) ;
	            if (f && (i < (op->i - 1))) {
	                op->va[i] = op->va[op->i - 1] ;
	                op->va[--op->i] = nullptr ;
	                op->fl.issorted = false ;
	            } else {
	                op->va[i] = nullptr ;
	                if (i == (op->i - 1)) {
	                    op->i -= 1 ;
		        }
	                f_fi = true ;
	            } /* end if */
	        } /* end if */
	        if (op->fl.oconserve) {
	            while (op->i > i) {
	                if (op->va[op->i - 1] != nullptr) break ;
	                op->i -= 1 ;
	            } /* end while */
	        } /* end if */
	        if (f_fi && (i < op->fi)) {
	            op->fi = i ;
	        } /* end */
	        rs = op->c ;
	    } /* end if (valid) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecitem_del) */

int vecitem_count(vecitem *op) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = op->c ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecitem_count) */

int vecitem_sort(vecitem *op,cmpf cf) noex {
	int		rs = SR_FAULT ;
	if (op && cf) ylikely {
	    rs = op->c ;
	    if (! op->fl.issorted) {
	        op->fl.issorted = true ;
	        if (op->c > 1) {
		    csize	alen = size_t(op->i) ;
		    csize	esize = sizeof(void *) ;
		    qsort_f	scf = qsort_f(cf) ;
	            qsort(op->va,alen,esize,scf) ;
	        } /* end */
	    } /* end */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecitem_sort) */

int vecitem_curbegin(vecitem *op,cur *curp) noex {
	int		rs = SR_FAULT ;
	if (op && curp) ylikely {
	    rs = SR_OK ;
	    *curp = curdef ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (curbegin) */

int vecitem_curend(vecitem *op,cur *curp) noex {
	int		rs = SR_FAULT ;
	if (op && curp) ylikely {
	    rs = SR_OK ;
	    *curp = curdef ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (curend) */

int vecitem_fetch(vecitem *op,cvoid *cep,cur *curp,cmpf cf,void *vrp) noex {
	void		**rpp = (void **) vrp ;
	int		rs = SR_FAULT ;
	int		i = 0 ;
	if (op && cep && cf) ylikely {
	    fetchargs	a ;
	    cur		acur = curdef ;
	    void	*aep = nullptr ;
	    rs = SR_OK ;
	    if (curp == nullptr) {
	        curp = &acur ;
	    } /* end */
	    if (rpp == nullptr) {
		rpp = &aep ;
	    } /* end */
	    a(cep,curp,cf,rpp) ;
	    if (curp->i < 0) {
		rs = vecitem_fetchbeg(op,&a) ;
		i = rs ;
	    } else {
		rs = vecitem_fetchcont(op,&a) ;
		i = rs ;
	    } /* end if (first or subsequent fetch) */
	    if (rpp) {
	        if (rs < 0) *rpp = nullptr ;
	    } /* end */
	} /* end if (non-null) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecitem_fetch) */

int vecitem_search(vecitem *op,cvoid *cep,cmpf cf,void *vrp) noex {
	void		**rpp = (void **) vrp ;
	cnullptr	np{} ;
	int		rs = SR_OK ;
	int		i = 0 ;
	if (op && cep && cf) ylikely {
	    void	**va = op->va ;
	    csize	alen = size_t(op->i) ;
	    csize	esize = sizeof(void *) ;
	    qsort_f	scf = qsort_f(cf) ;
	    rs = SR_OK ;
	    if (op->fl.osorted && (! op->fl.issorted)) {
	        op->fl.issorted = true ;
	        if (op->c > 1) {
	            qsort(va,alen,esize,scf) ;
	        }
	    } /* end if (sorting) */
	    if (op->fl.issorted) {
	        voidpp	spp ;
	        rs = SR_NOTFOUND ;
	        if ((spp = voidpp(bsearch(&cep,va,alen,esize,scf))) != np) {
	            i = intconv(spp - op->va) ;
	            rs = SR_OK ;
	        }
	    } else {
	        for (i = 0 ; i < op->i ; i += 1) {
		    cvoid	*oep = op->va[i] ;
	            if (oep) {
	                if ((*cf)(&cep,&oep) == 0) break ;
	            }
	        } /* end for */
	        rs = (i < op->i) ? SR_OK : SR_NOTFOUND ;
	    } /* end if (sorted or not) */
	    if (rpp) {
	        *rpp = (rs >= 0) ? op->va[i] : nullptr ;
	    } /* end */
	} /* end if (non-null) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecitem_search) */

int vecitem_find(vecitem *op,cvoid *cep,int len) noex {
	int		rs = SR_FAULT ;
	int		i = 0 ; /* return-value */
	if (op && cep) ylikely {
	    rs = SR_INVALID ;
	    if (len > 0) ylikely {
	        for (i = 0 ; i < op->i ; i += 1) {
		    void *ep = op->va[i] ;
	            if (ep) {
	                if (cmpmem(ep,cep,len) == 0) break ;
		    } /* end */
	        } /* end for */
	        rs = (i < op->i) ? SR_OK : SR_NOTFOUND ;
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecitem_find) */

int vecitem_getvec(vecitem *op,void **rpp) noex {
	int		rs = SR_FAULT ;
	if (op && rpp) ylikely {
	    rs = op->c ;
	    *rpp = op->va ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecitem_getvec) */

int vecitem_audit(vecitem *op) noex {
	int		rs = SR_FAULT ;
	int		c = 0 ;
	if (op) ylikely {
	    rs = SR_OK ;
	    for (int i = 0 ; i < op->i ; i += 1) {
	        void	*ep = op->va[i] ;
	        int		*ip ;
	        if (ep) {
	            c += 1 ;
	            ip = (int *) op->va[i] ;
	            rs |= *ip ;		/* access might SEGFAULT */
	        }
	    } /* end for */
	    rs = (c == op->c) ? SR_OK : SR_BADFMT ;
	} /* end if (valid) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (vecitem_audit) */


/* private subroutines */

consteval int mkoptmask() noex {
	int		m = 0 ;
	m |= vecitemm.reuse ;
	m |= vecitemm.compact ;
	m |= vecitemm.swap ;
	m |= vecitemm.stationary ;
	m |= vecitemm.conserve ;
	m |= vecitemm.sorted ;
	m |= vecitemm.ordered ;
	return m ;
} /* end subroutine (mkoptmask) */

local int vecitem_setopts(vecitem *op,int vo) noex {
	constexpr int	optmask = mkoptmask() ;
	int		rs = SR_INVALID ;
	op->fl = {} ;
	if ((vo & (compl optmask)) == 0) ylikely {
	    rs = SR_OK ;
	    if (vo & vecitemm.reuse)		op->fl.oreuse		= true ;
	    if (vo & vecitemm.swap)		op->fl.oswap		= true ;
	    if (vo & vecitemm.stationary)	op->fl.ostationary	= true ;
	    if (vo & vecitemm.compact)		op->fl.ocompact		= true ;
	    if (vo & vecitemm.sorted)		op->fl.osorted		= true ;
	    if (vo & vecitemm.ordered)		op->fl.oordered		= true ;
	    if (vo & vecitemm.conserve)		op->fl.oconserve	= true ;
	} /* end if (valid options) */
	return rs ;
} /* end subroutine (vecitem_setopts) */

local int vecitem_extend(vecitem *op) noex {
	int		rs = SR_OK ;
	if ((op->i + 1) > op->n) {
	    cint	esz = szof(char **) ;
	    int		nn ;
	    int		sz ;
	    void	*na{} ;
	    if (op->va == nullptr) {
	        nn = VECITEM_DEFENTS ;
	        sz = (nn + 1) * esz ;
	        rs = libmem.mall(sz,&na) ;
	    } else {
	        nn = (op->n + 1) * 2 ;
	        sz = (nn + 1) * esz ;
	        rs = libmem.rall(op->va,sz,&na) ;
	        op->va = nullptr ;
	    } /* end if */
	    if (rs >= 0) {
	        op->va = (void **) na ;
	        op->n = nn ;
	    } /* end if (ok) */
	} /* end if (extension required) */
	return rs ;
} /* end subroutine (vecitem_extend) */

local int vecitem_iget(vecitem *op,int i,void **gpp) noex {
	int		rs = SR_FAULT ;
	if (op && gpp) ylikely {
	    rs = SR_NOTFOUND ;
	    *gpp = nullptr ;
	    if ((i >= 0) && (i < op->i)) {
		rs = SR_OK ;
	        *gpp = (op->va)[i] ;
	    } /* end */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecitem_iget) */

local int vecitem_fetchbeg(vecitem *op,fetchargs *ap) noex {
	int		rs ;
	cvoid		*cep = ap->cep ;
	cur		*curp = ap->curp ;
	cmpf		cf = ap->cf ;
	void		**rpp = ap->rpp ;
	int		i = 0 ;
	curp->c = 0 ;
	if ((rs = vecitem_search(op,cep,cf,rpp)) > 0) ylikely {
	    auto	vig = vecitem_iget ;
	    int		j{} ;
	    i = rs ;
            if (op->fl.osorted) {
                void    *last = *rpp ;
                cint    js = (rs - 1) ;
                auto    lamb = [&]() noex {
                    return (j >= 0) && ((rs = vig(op,j,rpp)) >= 0) ; 
                } ;
                for (j = js ; lamb() ; j -= 1) {
                    if (cf(&cep,cvoidpp(rpp)) != 0) break ;
                    last = *rpp ;
                } /* end for */
                curp->i = (j + 1) ;
                *rpp = last ;
		i = curp->i ;
                rs = curp->i ;
            } else {
                curp->i = rs ;
            } /* end */
	} /* end if (search) */
	if (rs >= 0) ylikely {
	    curp->i = i ;
	    curp->c = 1 ;
	} /* end */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecitem_fetchbeg) */

local int vecitem_fetchcont(vecitem *op,fetchargs *ap) noex {
	int		rs = SR_OK ;
	cvoid		*cep = ap->cep ;
	cur		*curp = ap->curp ;
	cmpf		cf = ap->cf ;
	void		**rpp = ap->rpp ;
	void		*tep{} ;
	int		i = 0 ;
        if (op->fl.osorted) {
            if (! op->fl.issorted) {
                op->fl.issorted = true ;
                if (op->c > 1) {
		    csize	alen = size_t(op->i) ;
                    csize	esize = sizeof(void *) ;
                    qsort_f     scf = qsort_f(cf) ;
                    qsort(op->va,alen,esize,scf) ;
                } /* end if (sorting) */
                if ((rs = vecitem_search(op,cep,cf,rpp)) >= 0) {
                    cint        is = rs ;
                    int         j{} ;
                    i = rs ;
                    if (is > 0) {
                        auto    vig = vecitem_get ;
                        cint    js = (is - 1) ;
                        void    *last = *rpp ;
                        auto	lamb = [&]() noex {
                            bool        f = true ;
                            f = f && (j >= 0) ;
                            f = f && ((rs = vig(op,j,rpp)) >= 0) ; 
                            return f ;
                        } ;
                        for (j = js ; lamb() ; j -= 1) {
                            if ((*cf)(&cep,cvoidpp(rpp)) != 0) break ;
                            last = *rpp ;
                        } /* end for */
                        i = (j + 1) ;
                        *rpp = last ;
                    } /* end if */
		    /* skip up to 'cp->c' count minus one number of matches */
                    i += (curp->c - 1) ;
                    curp->i = i ;
                } else {
                    curp->i = op->i ;
                }
            } /* end if (it was out-of-order) */
	    /* return the next one */
            i = (curp->i + 1) ;
	    if (rs >= 0) {
                if ((rs = vecitem_iget(op,i,&tep)) >= 0) {
                    cvoid   *ctep = cvoidp(tep) ;
                    if ((*cf)(&cep,&ctep) != 0) {
                        rs = SR_NOTFOUND ;
                    }
                } /* end if (vecitem_iget) */
	    } /* end if (ok) */
        } else {
            cint        is = (curp->i + 1) ;
            auto	lamb = [&]() noex {
                return ((rs = vecitem_iget(op,i,&tep)) >= 0) ;
            } ; /* end lambda */
            for (i = is ; lamb() ; i += 1) {
                if (tep) {
                    cvoid       *ctep = cvoidp(tep) ;
                    if ((*cf)(&cep,&ctep) == 0) break ;
                }
            } /* end for */
        } /* end if (sorted policy or not) */
        if (rs >= 0) {
            curp->i = i ;
            curp->c += 1 ;
            if (rpp) *rpp = tep ;
        } /* end if (ok) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecitem_fetchcont) */

int vecitem::start(int an,int ao) noex {
	return vecitem_start(this,an,ao) ;
} /* end method */

int vecitem::add(cvoid *ep,int el) noex {
	return vecitem_add(this,ep,el) ;
} /* end method */

int vecitem::get(int ai,void *rp) noex {
	return vecitem_get(this,ai,rp) ;
} /* end method */

int vecitem::find(cvoid *ep,int el) noex {
    	return vecitem_find(this,ep,el) ;
} /* end method */

int vecitem::fetch(cvoid *ep,vecitem_cur *curp,vecitem_cmpf cf,void *rp) noex {
    	return vecitem_fetch(this,ep,curp,cf,rp) ;
} /* end method */

int vecitem::search(cvoid *ep,vecitem_cmpf cf,void *rp) noex {
    	return vecitem_search(this,ep,cf,rp) ;
} /* end method */

int vecitem::sort(vecitem_cmpf cf) noex {
    	return vecitem_sort(this,cf) ;
} /* end method */

int vecitem::getvec(void **rpp) noex {
	return vecitem_getvec(this,rpp) ;
} /* end method */

void vecitem::dtor() noex {
	if (cint rs = finish ; rs < 0) {
	    ulogerror("vecitem",rs,"fini-finish") ;
	}
} /* end method (vecitem_iter::dtor) */

vecitem::operator int () noex {
    	return vecitem_count(this) ;
} /* end method (vecitem_iter::operator) */

int vecitem_co::operator () (int a) noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case vecitemmem_del:
	        rs = vecitem_del(op,a) ;
	        break ;
	    case vecitemmem_count:
	        rs = vecitem_count(op) ;
	        break ;
	    case vecitemmem_audit:
	        rs = vecitem_audit(op) ;
	        break ;
	    case vecitemmem_finish:
	        rs = vecitem_finish(op) ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (vecitem_co::operator) */

bool vecitem_iter::operator == (const vecitem_iter &oit) noex {
	return (va == oit.va) && (i == oit.i) && (ii == oit.ii) ;
} /* end method (vecitem_iter::operator) */

bool vecitem_iter::operator != (const vecitem_iter &oit) noex {
	bool		f = false ;
	f = f || (va != oit.va) ;
	f = f || (ii != oit.ii) ;
	if (!f) {
	    f = (i < oit.i) ;
	} /* end */
	return f ;
} /* end method (vecitem_iter::operator) */

vecitem_iter vecitem_iter::operator + (int n) const noex {
	vecitem_iter	rit(va,i,i) ;
	rit.i = ((rit.i + n) >= 0) ? (rit.i + n) : 0 ;
	return rit ;
} /* end method (vecitem_iter::operator) */

vecitem_iter vecitem_iter::operator += (int n) noex {
	vecitem_iter	rit(va,i,i) ;
	i = ((i + n) >= 0) ? (i + n) : 0 ;
	rit.i = i ;
	return rit ;
} /* end method (vecitem_iter::operator) */

vecitem_iter vecitem_iter::operator ++ () noex { /* pre */
	increment() ;
	return (*this) ;
} /* end method (vecitem_iter::operator) */

vecitem_iter vecitem_iter::operator ++ (int) noex { /* post */
	vecitem_iter	pre(*this) ;
	increment() ;
	return pre ;
} /* end method (vecitem_iter::operator) */

void vecitem_iter::increment(int n) noex {
	if ((i + n) < 0) n = -i ;
	if (n != 0) {
	    i += n ;
	    while ((i < ii) && (va[i] == nullptr)) {
	        i += 1 ;
	    } /* end while */
	} /* end if */
} /* end method (vecitem_iter::increment) */


