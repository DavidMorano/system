/* vecsorthand SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* vector of sorted handles */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-28, David A-D- Morano
	Module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Object:
	vecsorthand

	Description:
	This object is used when the caller just wants to store an
	item in a sorted (flat) list.  This object is a vector-type
	object that stores pointers to the caller data objects to
	be stored.  But the list is maintained in a sorted order
	(using a comparison subroutine given by the caller).

*******************************************************************************/

#include	<envstandards.h>	/* MUST be ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */

#include	"vecsorthand.h"


/* local defines */

#define	VECSORTHAND_DEFENTS	10


/* imported namespaces */

using libuc::libmem ;			/* variable */


/* local typedefs */

typedef vecsorthand_cmpf	cmp_f ; /* Cmp-Function */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

template<typename ... Args>
local int vecsorthand_ctor(vecsorthand *op,Args ... args) noex {
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = SR_OK ;
	    op->va = nullptr ;
	    op->cnt = 0 ;
	    op->idx = 0 ;
	    op->xten = 0 ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecsorthand_ctor) */

local int	vecsorthand_extend(vecsorthand *) noex ;
local int	topidx(int) noex ;


/* local variables */

cint		defents = VECSORTHAND_DEFENTS ;


/* exported variables */


/* exported subroutines */

int vecsorthand_start(vecsorthand *op,cmp_f cmpfunc,int vn) noex {
	int		rs ;
	if (vn <= 1) vn = defents ;
	if ((rs = vecsorthand_ctor(op,cmpfunc)) >= 0) ylikely {
	    cint	sz = (szof(void **) * (vn + 1)) ;
	    if (void *vp ; (rs = libmem.mall(sz,&vp)) >= 0) ylikely {
	        op->va = voidpp(vp) ;
	        op->xten = vn ;
	        {
	            op->va[0] = nullptr ;
	            op->cmpf = cmpfunc ;
	        }
	    } /* end if (memory-acquire) */
	} /* end if (vecsorthand_ctor) */
	return rs ;
} /* end subroutine (vecsorthand_start) */

int vecsorthand_finish(vecsorthand *op) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (op) ylikely {
	    rs = SR_OK ;
	    if (op->va) ylikely {
	        rs1 = libmem.free(op->va) ;
	        if (rs >= 0) rs = rs1 ;
	        op->va = nullptr ;
	    } /* end if (memory-release) */
	    op->cnt = 0 ;
	    op->idx = 0 ;
	    op->xten = 0 ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecsorthand_finish) */

int vecsorthand_add(vecsorthand *op,cvoid *nep) noex {
	int		rs = SR_FAULT ;
	int		i = 0 ;
	if (op && nep) ylikely {
	    rs = SR_NOTOPEN ;
	    if (op->va) ylikely {
	        if ((rs = vecsorthand_extend(op)) >= 0) ylikely {
		    if (op->idx > 0) ylikely {
		        cauto	cf = op->cmpf ;
			int	rc = -1 ;
	                int	bot = 0 ;
	                int	top = topidx(op->idx) ;
	                i = (bot + top) / 2 ;
	                while ((top - bot) > 0) {
	                    if ((rc = cf(nep,op->va[i])) < 0) {
	                        top = i - 1 ;
	                    } else if (rc > 0) {
	                        bot = i + 1 ;
	                    } else {
	                        break ;
		            }
	                    i = (bot + top) / 2 ;
	                } /* end while */
	                if (i < op->idx) {
	                    if ((rc != 0) && (cf(nep,op->va[i]) > 0)) {
	                        i += 1 ;
	                    } /* end if */
	                    for (int j = (op->idx - 1) ; j >= i ; j -= 1) {
	                        op->va[j + 1] = op->va[j] ;
	                    } /* end for */
	                } /* end if */
		    } /* end if (non-zero positive) */
	            op->va[i] = voidpp(nep) ;
	            op->idx += 1 ;
	            op->va[op->idx] = nullptr ;
	            op->cnt += 1 ;		/* increment list count */
	        } /* end if (vecsorthand_extend) */
	    } /* end if (open) */
	} /* end if (non-null) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecsorthand_add) */

int vecsorthand_get(vecsorthand *op,int i,void *vp) noex {
	int		rs = SR_NOTFOUND ;
	if (op && vp) ylikely {
	    rs = SR_NOTOPEN ;
	    if (op->va) ylikely {
		void		*rval = nullptr ;
		rs = SR_NOTFOUND ;
		if ((i >= 0) && (i < op->idx)) ylikely {
	    	    rval = op->va[i] ;
	    	    rs = i ;
		} /* end if */
	        if (vp) {
	            void	**rpp = voidpp(vp) ;
	            *rpp = rval ;
	        } /* end */
	    } /* end if (open) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecsorthand_get) */

int vecsorthand_del(vecsorthand *op,int i) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = SR_NOTOPEN ;
	    if (op->va) ylikely {
		rs = SR_NOTFOUND ;
	        if ((i >= 0) && (i < op->idx)) ylikely {
	            op->idx -= 1 ;
	            for (int j = i ; j < op->idx ; j += 1) {
	                op->va[j] = op->va[j + 1] ;
	            } /* end for */
	            op->va[op->idx] = nullptr ;
	            op->cnt -= 1 ;		/* decrement list count */
	            rs = op->cnt ;
	        } /* end if */
	    } /* end if (open) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecsorthand_del) */

int vecsorthand_delent(vecsorthand *op,cvoid *ep) noex {
	int		rs = SR_FAULT ;
	int		i = 0 ; /* return-value */
	if (op && ep) ylikely {
	    rs = SR_NOTOPEN ;
	    if (op->va) ylikely {
	        cint	n = op->idx ;
	        bool	f = false ;
	        rs = SR_NOTFOUND ;
	        for (i = 0 ; i < n ; i += 1) {
	            f = (op->va[i] == ep) ;
	            if (f) break ;
	        } /* end for */
	        if (f) {
	            rs = vecsorthand_del(op,i) ;
	        }
	    } /* end if (open) */
	} /* end if (non-null) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecsorthand_delent) */

int vecsorthand_count(vecsorthand *op) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = SR_NOTOPEN ;
	    if (op->va) ylikely {
		rs = op->cnt ;
	    } /* end if (open) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (vecsorthand_count) */

int vecsorthand_present(vecsorthand *op,cvoid *p) noex {
	int		rs = SR_FAULT ;
	int		i = 0 ;
	if (op && p) ylikely {
	    rs = SR_NOTOPEN ;
	    if (op->va) ylikely {
	        cint	n = op->idx ;
		rs = SR_NOTFOUND ;
		for (i = 0 ; i < n ; i += 1) {
		    if (cvoid *ep = op->va[i]) {
			if (ep == p) break ;
		    } /* end if (non-null) */
		} /* end for */
		if (i < op->idx) rs = SR_OK ;
	    } /* end if (open) */
	} /* end if (non-null) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecsorthand_present) */

int vecsorthand_search(vecsorthand *op,cvoid *ep,void *vrp) noex {
	int		rs = SR_FAULT ;
	int		i = 0 ;
	if (op && ep) ylikely {
	    rs = SR_NOTOPEN ;
	    if (op->va) ylikely {
		rs = SR_NOTFOUND ;
		if (op->idx > 0) ylikely {
		    cauto	cf = op->cmpf ;
		    int		rc = -1 ;
	            int		bot = 0 ;
	            int		top = topidx(op->idx) ;
	            i = (bot + top) / 2 ;
		    cauto lamb = [&op,&cf,&ep] (int ii) noex {
			return cf(ep,op->va[ii]) ;
		    } ; /* end lambda */
		    while (((top - bot) > 0) && ((rc = lamb(i)) != 0)) {
		        if (rc < 0) {
	                    top = i - 1 ;
	                } else {
	                    bot = i + 1 ;
		        }
	                i = (bot + top) / 2 ;
	            } /* end while */
	            if (rc == 0) {
			rs = SR_OK ;
		    } else if (i < op->idx) {
	                if (cf(ep,op->va[i]) == 0) rs = SR_OK ;
		    }
		} /* end if (have entries) */
		if (vrp) {
	    	    void	**rpp = voidpp(vrp) ;
	    	    *rpp = ((rs >= 0) ? op->va[i] : nullptr) ;
		}
	    } /* end if (open) */
	} /* end if (non-null) */
	return (rs >= 0) ? i : rs ;
} /* end subroutine (vecsorthand_search) */


/* private subroutines */

local int vecsorthand_extend(vecsorthand *op) noex {
	int		rs = SR_OK ;
	if ((op->idx + 1) > op->xten) {
	    cint	ndef = defents ;
	    int		ne ;
	    int		sz ;
	    void	**nva{} ;
	    if (op->xten == 0) {
	        ne = ndef ;
	        sz = (ne * szof(void **)) ;
	        rs = libmem.mall(sz,&nva) ;
	    } else {
	        ne = (op->xten * 2) ;
	        sz = (ne * szof(void **)) ;
	        rs = libmem.rall(op->va,sz,&nva) ;
	    } /* end if */
	    if (rs >= 0) ylikely {
	        op->va = nva ;
	        op->xten = ne ;
		op->va[op->idx] = nullptr ;
	    } /* end if (ok) */
	} /* end if */
	return rs ;
} /* end subroutine (vecsorthand_extend) */

int vecsorthand::start(cmp_f cf,int vn) noex {
	return vecsorthand_start(this,cf,vn) ;
} /* end method */

int vecsorthand::add(cvoid *nep) noex {
	return vecsorthand_add(this,nep) ;
} /* end method */

int vecsorthand::get(int ai,void *rvp) noex {
	return vecsorthand_get(this,ai,rvp) ;
} /* end method */

int vecsorthand::present(cvoid *p) noex {
	return vecsorthand_present(this,p) ;
} /* end method */

int vecsorthand::delent(cvoid *p) noex {
	return vecsorthand_delent(this,p) ;
} /* end method (vecsorthand::delent) */

int vecsorthand::search(cvoid *p,void *rp) noex {
	return vecsorthand_search(this,p,rp) ;
} /* end method (vecsorthand::search) */

void vecsorthand::dtor() noex {
	if (cint rs = finish ; rs < 0) {
	    ulogerror("vecsorthand",rs,"fini-finish") ;
	} /* end */
} /* end method (vecsorthand::dtor) */

vecsorthand::operator int () noex {
	int		rs = SR_NOTOPEN ;
	if (cmpf) {
	    rs = cnt ;
	} /* end */
	return rs ;
} /* end method (vecsorthand::operator) */

int vecsorthand_co::operator () (int ai) noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case vecsorthandmem_count:
	        rs = vecsorthand_count(op) ;
	        break ;
	    case vecsorthandmem_del:
	        rs = vecsorthand_del(op,ai) ;
	        break ;
	    case vecsorthandmem_finish:
	        rs = vecsorthand_finish(op) ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (vecsorthand_co::operator) */

local int topidx(int i) noex {
    	if (i > 0) {
	    i -= 1 ;
	} /* end */
	return i ;
} /* end subroutine (topidx) */


