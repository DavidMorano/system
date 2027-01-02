/* fsdirs SUPPORT (File-System-Directories) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* file-system directory tree (traversing) */
/* version %I% last-modified %G% */

#define	CF_DEBUG	1		/* debugging */

/* revision history:

	= 1998-11-01, David A­D­ Morano
	Originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Obsolete:
	fsdirs

	Description:
	This subroutine is not similar to the 'ftw' subroutine.
	That subroutine "walks" the directory tree and calls a
	user-supplied function at each entry.  This module is quite
	different from 'ftw' and 'wdt' in that it allows the caller
	to intermix directory functions with other caller activities.
	It allows this by "reading" and entry in a similar way as
	FSDIR allows.  The caller "opens" an object and then performs
	operations on it like reading a directory entry.  After the
	caller is finished with all directory functions on this
	object, the object should be "closed".

	Synopsis:
	int fsdirs_open(fsdirs *op,cchar *dname,int opts) noex

	Arguments:
	op		object pointer
	dname		directory name to process
	opts		options for processing

	Returns:
	>=0		good
	<0		bad in some way! (system-return)

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/types.h>		/* POSIX® */
#include	<sys/param.h>		/* POSIX® */
#include	<sys/stat.h>		/* POSIX® */
#include	<fcntl.h>		/* POSIX® */
#include	<unistd.h>		/* POSIX® */
#include	<climits>		/* CSTD */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD */
#include	<new>			/* C++STD placement-new */
#include	<bitset>		/* C++STD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<filetypes.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<ucfileop.h>		/* LIBUC */
#include	<ucgetx.h>		/* LIBUC */
#include	<bufsizeget.h>		/* LIBUC */
#include	<fsdir.h>		/* LIBUC */
#include	<fifostr.h>		/* LIBUC */
#include	<matstr.h>		/* LIBUC */
#include	<hasx.h>		/* LIBUC */
#include	<isch.h>		/* LIBUC */
#include	<isnot.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */
#include	<deb.hh>		/* LIBU */

#include	"fsdirs.h"

#pragma		GCC dependency		"mod/libutil.ccm"
#pragma		GCC dependency		"mod/umisc.ccm"

import libutil ;			/* |memclear(3u)| */
import umisc ;				/* |mknpath(3u)| */
import deb ;				/* debugging LIBU */

/* local defines */

#define	FSDIRS_NENTS	50

#define	FSDIRS_MTYPE1	(FSDIRS_MREG | FSDIRS_MBLOCK)
#define	FSDIRS_MTYPE2	(FSDIRS_MPIPE | FSDIRS_MSOCK)
#define	FSDIRS_MTYPE3	(FSDIRS_MDIR | FSDIRS_MCHAR)
#define	FSDIRS_MTYPE		\
	    (FSDIRS_MTYPE1 | FSDIRS_MTYPE2 | FSDIRS_MTYPE3)

#define	DI		dirid

#define	MAXLINKLEN_MULT	4

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif


/* imported namespaces */

using std::bitset ;			/* type */
using libu::sncpy ;			/* subroutine */


/* local typedefs */

typedef ino_t		ui ;


/* external subroutines */


/* external variables */


/* local structures */

struct dirid {
	ino_t		ino ;
	dev_t		dev ;
} ; /* end struct (dirid) */

namespace {
    struct vars {
	int		maxpathlen ;
	int		maxlinklen ;
	operator int	() noex ;
    } ; /* end struct (vars) */
} /* end namespace */


/* forward references */

/****
	fifostr		*dqp ;		directory-queue-pointer
	fsdir		*dirp ;		directory-pointer
	hdb		*dip ;		directory-id-pointer
****/

template<typename ... Args>
local int fsdirs_ctor(fsdirs *op,Args ... args) noex {
    	FSDIRS		*hop = op ;
	cnullptr	np{} ;
	cnothrow	nt{} ;
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    memclear(hop) ;
	    rs = SR_NOMEM ;
	    if ((op->dqp = new(nt) fifostr) != np) ylikely {
	        if ((op->dirp = new(nt) fsdir) != np) ylikely {
	            if ((op->dip = new(nt) hdb) != np) ylikely {
			rs = SR_OK ;
		    } /* end if (new-hdb) */
		    if (rs < 0) {
			delete op->dirp ;
			op->dirp = nullptr ;
		    } /* end if (error) */
		} /* end if (new-fsdir) */
		if (rs < 0) {
		    delete op->dqp ;
		    op->dqp = nullptr ;
		} /* end if (error) */
	    } /* end if (new-fifostr) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (fsdirs_ctor) */

local int fsdirs_dtor(fsdirs *op) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = SR_OK ;
	    if (op->dip) ylikely {
		delete op->dip ;
		op->dip = nullptr ;
	    } /* end if (delete-hdb) */
	    if (op->dirp) ylikely {
		delete op->dirp ;
		op->dirp = nullptr ;
	    } /* end if (delete-fsdir) */
	    if (op->dqp) ylikely {
		delete op->dqp ;
		op->dqp = nullptr ;
	    } /* end if (delete-fifostr) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (fsdirs_dtor) */

template<typename ... Args>
local inline int fsdirs_magic(fsdirs *op,Args ... args) noex {
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = (op->magval == FSDIRS_MAGIC) ? SR_OK : SR_NOTOPEN ;
	} /* end */
	return rs ;
} /* end subroutine (fsdirs_magic) */

local int fsdirs_sel		(fsdirs *) noex ;
local int fsdirs_trackbeg	(fsdirs *) noex ;
local int fsdirs_trackend	(fsdirs *) noex ;
local int fsdirs_dirbeg		(fsdirs *) noex ;
local int fsdirs_diradd		(fsdirs *,dev_t,ino_t) noex ;
local int fsdirs_dirhave	(fsdirs *,dev_t,ino_t,dirid **) noex ;
local int fsdirs_dirend		(fsdirs *) noex ;

local int dirid_start		(dirid *,dev_t,ino_t) noex ;
local int dirid_finish		(dirid *) noex ;

local int	cmpdirid(dirid *,dirid *,int) noex ;
local uint	hashdirid(cvoid *,int) noex ;
local bool	isPerm(int) noex ;

local inline bool btst(ushort v,int n) noex {
    	return bool((v >> n) & 1) ;
} /* end subroutine (btst) */


/* local variables */

static vars		var ;
cbool			f_debug		= CF_DEBUG ;


/* exported variables */

const fsdirsms		fsdirsm ;	/* FSDIRS mask */


/* exported subroutines */

local int	fsdirs_opener(fsdirs *,cchar *) noex ;

int fsdirs_open(fsdirs *op,cchar *dname,int opts) noex {
	int		rs ;
	if ((rs = fsdirs_ctor(op,dname)) >= 0) ylikely {
	    if (static cint rsv = var ; (rs = rsv) >= 0) ylikely {
	        op->opts = opts ;
	        if ((rs = fifostr_start(op->dqp)) >= 0) ylikely {
		    cint	sz = (var.maxlinklen + 1) ;
		    if (char *lp ; (rs = lm_mall(sz,&lp)) >= 0) ylikely {
			op->llen = rs ;
			op->lbuf = lp ;
			if (char *bp ; (rs = lm_mn(&bp)) >= 0) ylikely {
			    op->nlen = rs ;
			    op->nbuf = bp ;
			    if ((rs = lm_mp(&bp)) >= 0) ylikely {
				op->bnbuf = bp ;
				op->bnlen = rs ;
			        if ((rs = fsdirs_sel(op)) >= 0) ylikely {
			            rs = fsdirs_opener(op,dname) ;
			        } /* end */
				if (rs < 0) {
				    lm_free(op->bnbuf) ;
				    op->bnbuf = nullptr ;
				    op->bnlen = 0 ;
				} /* end if (error) */
			    } /* end if (memory-acquire) */
			    if (rs < 0) {
			        lm_free(op->nbuf) ;
			        op->nbuf = nullptr ;
				op->nlen = 0 ;
			    } /* end if (error) */
			} /* end if (memory-acquire) */
			if (rs < 0) {
			    lm_free(op->lbuf) ;
			    op->lbuf = nullptr ;
			    op->llen = 0 ;
			} /* end if (error) */
		    } /* end if (memory_allocation) */
	            if (rs < 0) {
	                fifostr_finish(op->dqp) ;
	            } /* end if (error) */
	        } /* end if (fifostr_start) */
	    } /* end if (vars) */
	    if (rs < 0) {
		fsdirs_dtor(op) ;
	    } /* end if (error) */
	} /* end if (fsdirs_ctor) */
	return rs ;
} /* end subroutine (fsdirs_open) */

local int fsdirs_opener(fsdirs *op,cchar *dname) noex {
    	cnullptr	np{} ;
    	cint		maxpath = var.maxpathlen ;
	int             rs = SR_OK ;
        cchar		*bdp = dname ;
        if ((bdp == np) || (cmpstr(bdp,".") == 0)) {
	    bdp = "" ;
	} /* end if */
        if (bdp[0] != '/') {
            if ((rs = uc_getcwd(op->bnbuf,maxpath)) >= 0) {
                op->bndlen = rs ;
                if (bdp[0] != eos) {
                    op->bnbuf[op->bndlen++] = '/' ;
		}
            } /* end */
        } /* end if */
        if (rs >= 0) ylikely {
            if (bdp[0]) {
                cint	cl = maxpath - op->bndlen ;
                rs = sncpy((op->bnbuf + op->bndlen),cl,bdp) ;
                op->bndlen += rs ;
            } /* end if */
            if (rs >= 0) ylikely {
                if ((rs = fsdir_open(op->dirp,op->bnbuf)) >= 0) {
                    op->fl.dir = true ;
                    if (op->bnbuf[op->bndlen - 1] != '/') {
                        op->bnbuf[op->bndlen++] = '/' ;
                    } /* end */
		    if ((rs = fsdirs_trackbeg(op)) >= 0) {
                        op->cdnlen = op->bndlen ;
                        op->magval = FSDIRS_MAGIC ;
                    } /* end */
                    if (rs < 0) {
                        fsdir_close(op->dirp) ;
                    } /* end if (error) */
                } /* end if (fsdir) */
            } /* end if (ok) */
        } /* end if (ok) */
	return rs ;
} /* end ubroutine (fsdirs_opener) */

int fsdirs_close(fsdirs *op) noex {
	int		rs ;
	int		rs1 ;
	DEBPRINTF("ent\n") ;
	if ((rs = fsdirs_magic(op)) >= 0) ylikely {
	    {
	    	rs1 = fsdirs_trackend(op) ;
                if (rs >= 0) rs = rs1 ;
	    } /* end */
	DEBPRINTF("mid1 rs=%d\n",rs) ;
            if (op->fl.dir) ylikely {
                op->fl.dir = false ;
                rs1 = fsdir_close(op->dirp) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
	DEBPRINTF("mid2 rs=%d\n",rs) ;
            if (op->bnbuf) ylikely {
                rs1 = lm_free(op->bnbuf) ;
                if (rs >= 0) rs = rs1 ;
                op->bnbuf = nullptr ;
            } /* end if (memory-release) */
	DEBPRINTF("mid3 rs=%d\n",rs) ;
            if (op->nbuf) ylikely {
                rs1 = lm_free(op->nbuf) ;
                if (rs >= 0) rs = rs1 ;
                op->nbuf = nullptr ;
                op->nlen = 0 ;
            } /* end if (memory-release) */
	DEBPRINTF("mid4 rs=%d\n",rs) ;
            if (op->lbuf) ylikely {
                rs1 = lm_free(op->lbuf) ;
                if (rs >= 0) rs = rs1 ;
                op->lbuf = nullptr ;
                op->llen = 0 ;
            } /* end if (memory-release) */
	DEBPRINTF("mid5 rs=%d\n",rs) ;
            if (op->dqp) ylikely {
                rs1 = fifostr_finish(op->dqp) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
	DEBPRINTF("mid6 rs=%d\n",rs) ;
            {
                rs1 = fsdirs_dtor(op) ;
                if (rs >= 0) rs = rs1 ;
            } /* end */
	DEBPRINTF("mid7 rs=%d\n",rs) ;
            op->magval = 0 ;
	} /* end if (magic) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (fsdirs_close) */

namespace {
    struct reader {
	fsdirs		*op ;
	ustat		*sbp ;
	char		*rbuf ;
	char		*cdnp ;
	int		rlen ;
	int		flen ;
	int		ndir ;
	reader(fsdirs *o,ustat *s,char *p,int l) noex : op(o) {
	    cdnp = nullptr ;
	    sbp = s ;
	    rbuf = p ;
	    rlen = l ;
	    flen = 0 ;
	    ndir = 0 ;
	} ; /* end ctor */
	operator int () noex ;
	int findent	() noex ;
	int procent	(fsdir_ent *,int) noex ;
	int proceof	() noex ;
	int procer	(ccp,int) noex ;
	int checkuniq	() noex ;
	int loader	() noex ;
	bool isselected	(mode_t) noex ;
    } ; /* end struct (reader) */
} /* end namespace */

int fsdirs_read(fsdirs *op,ustat *sbp,char *rbuf,int rlen) noex {
	int		rs ;
	DEBPRINTF("ent\n") ;
	if (rlen < 0) rlen = var.maxpathlen ;
	if ((rs = fsdirs_magic(op,sbp,rbuf)) >= 0) ylikely {
	    reader ro(op,sbp,rbuf,rlen) ;
	    rs = ro ;
	} /* end if (magic) */
	if (rs >= 0) DEBPRINTF("rbuf=%s\n",rbuf) ;
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (fsdirs_read) */

reader::operator int () noex {
	int		rs ;
	int		len = 0 ; /* return-value */
	DEBPRINTF("ent\n") ;
	rbuf[0] = eos ;
	if ((rs = findent()) >= 0) ylikely {
	    if (cdnp && (! op->fl.feof)) ylikely {
	        rs = mknpath(rbuf,rlen,cdnp) ;
	        len = rs ;
	    } /* end if */
	} /* end if (findent) */
	DEBPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end method (reader::operator) */

int reader::findent() noex {
    	int		rs = SR_OK ;
	DEBPRINTF("ent\n") ;
	while ((rs >= 0) && (! op->fl.feof)) {
	    fsdir_ent	de ;
	    cdnp = nullptr ;
	DEBPRINTF("whi-top\n") ;
	    if ((rs = fsdir_read(op->dirp,&de,op->nbuf,op->nlen)) > 0) {
		rs = procent(&de,rs) ;
	    } else if (rs == 0) { /* EOF on directory read */
		rs = proceof() ;
	    } /* end if (directory-read) */
	DEBPRINTF("whi-bot rs=%d\n",rs) ;
	    if (rs > 0) break ;
	} /* end while (outer) */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (reader::findent) */

int fsdirs_prune(fsdirs *op,con mainv prune) noex {
    	int		rs ;
	DEBPRINTF("ent\n") ;
	if ((rs = fsdirs_magic(op,prune)) >= 0) ylikely {
	    op->prunearr = prune ;
	} /* end */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (fsdirs_prune) */


/* private subroutines */

constexpr cint	selsz = DT_OVERLAST ;

local void bset(bitset<selsz> &v,int n) noex {
    	v[n] = true ;
} /* end subroutine */

local int fsdirs_sel(fsdirs *op) noex {
    	const fsdirsms	*dtp = &fsdirsm ;
	bitset<selsz>	sel ;
    	cint		opts = op->opts ;
    	int		rs = SR_OK ;
	if (opts & dtp->pipe)	bset(sel,DT_PIPE) ;
	if (opts & dtp->chr)	bset(sel,DT_CHR) ;
	if (opts & dtp->dir)	bset(sel,DT_DIR) ;
	if (opts & dtp->name)	bset(sel,DT_NAME) ;
	if (opts & dtp->blk)	bset(sel,DT_BLK) ;
	if (opts & dtp->reg)	bset(sel,DT_REG) ;
	if (opts & dtp->lnk)	bset(sel,DT_LNK) ;
	if (opts & dtp->sock)	bset(sel,DT_SOCK) ;
	if (opts & dtp->door)	bset(sel,DT_DOOR) ;
	if (opts & dtp->wht)	bset(sel,DT_WHT) ;
	{
	    culong vset = sel.to_ulong() ;
	    op->selset = ushortconv(vset) ;
	}
	return rs ;
} /* end subroutine (fsdirs_sel) */

local int fsdirs_trackbeg(fsdirs *op) noex {
    	int		rs = SR_OK ;
        if (op->opts & FSDIRS_MUNIQDIR) ylikely {
            if ((rs = fsdirs_dirbeg(op)) >= 0) ylikely {
                if (ustat sb ; (rs = uc_stat(op->bnbuf,&sb)) >= 0) ylikely {
                    con dev_t   dev = sb.st_dev ;
                    con ino_t   ino = sb.st_ino ;
                    rs = fsdirs_diradd(op,dev,ino) ;
                } /* end if (stat) */
                if (rs < 0) {
                    fsdirs_dirend(op) ;
                } /* end if (error) */
            } /* end if (dir-tracking) */
        } /* end if (uniq traversal requested) */
	return rs ;
} /* end subroutine (fsdirs_trackbeg) */

local int fsdirs_trackend(fsdirs *op) noex {
    	int		rs = SR_OK ;
	int		rs1 ;
        if (op->fl.dirids) {
            rs1 = fsdirs_dirend(op) ;
            if (rs >= 0) rs = rs1 ;
        } /* end */
	return rs ;
} /* end subroutine (fsdirs_trackend) */

local int fsdirs_dirbeg(fsdirs *op) noex {
	hdb		*dbp = op->dip ;
	cint		ne = FSDIRS_NENTS ;
	cint		at = 1 ;	/* use |lookaside(3dam)| */
	int		rs ;
	hdbcmp_f	cmp = hdbcmp_f(cmpdirid) ;
	if ((rs = hdb_start(dbp,ne,at,hashdirid,cmp)) >= 0) ylikely {
	    op->fl.dirids = true ;
	} /* end */
	return rs ;
} /* end subroutine (fsdirs_dirbeg) */

local int fsdirs_dirend(fsdirs *op) noex {
	int		rs = SR_OK ;
	int		rs1 ;
	if (op->fl.dirids) {
	    hdb		*dbp = op->dip ;
	    hdb_dat	key ;
	    hdb_dat	val ;
	    op->fl.dirids = false ;
	    if (hdb_cur	cur ; (rs1 = hdb_curbeg(dbp,&cur)) >= 0) ylikely {
	        dirid	*dip ;
	        while (hdb_curenum(dbp,&cur,&key,&val) >= 0) {
	            if (dip = (dirid *) val.buf ; dip) {
			{
	                rs1 = dirid_finish(dip) ;
	                if (rs >= 0) rs = rs1 ;
			}
			{
	                rs1 = lm_free(dip) ;
	                if (rs >= 0) rs = rs1 ;
			}
	            } /* end if */
	        } /* end while */
	        hdb_curend(dbp,&cur) ;
	    } /* end if (cursor) */
	    if (rs >= 0) rs = rs1 ;
	    {
	        rs1 = hdb_finish(op->dip) ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end */
	} /* end if (was activated) */
	return rs ;
} /* end subroutine (fsdirs_dirend) */

local int fsdirs_diradd(fsdirs *op,dev_t dev,ino_t ino) noex {
	hdb		*dbp = op->dip ;
	hdb_dat		key ;
	hdb_dat		val ;
	cint		sz = szof(dirid) ;
	int		rs ;
	if (dirid *dip ; (rs = lm_mall(sz,&dip)) >= 0) ylikely {
	    if ((rs = dirid_start(dip,dev,ino)) >= 0) ylikely {
	        key.buf = dip ;
	        key.len = szof(ino_t) + szof(dev_t) ;
	        val.buf = dip ;
	        val.len = sz ;
	        rs = hdb_store(dbp,key,val) ;
	        if (rs < 0) {
	            dirid_finish(dip) ;
		} /* end if (error) */
	    } /* end if (dirid-start) */
	    if (rs < 0) {
	        lm_free(dip) ;
	    } /* end if (error) */
	} /* end if (memory-acquire) */
	return rs ;
} /* end subroutine (fsdirs_diradd) */

local int fsdirs_dirhave(fsdirs *op,dev_t d,ui ino,dirid **rpp) noex {
	hdb		*dbp = op->dip ;
	hdb_dat		key ;
	hdb_dat		val ;
	dirid		did{} ;
	cnullptr	np{} ;
	int		rs ;
	int		fhave = false ; /* return-value */
	did.ino = ino ;
	did.dev = d ;
	key.buf = &did ;
	key.len = szof(dirid) ;
	if ((rs = hdb_fetch(dbp,key,np,&val)) >= 0) ylikely {
	    if (rpp) *rpp = (dirid *) val.buf ;
	    fhave = true ;
	} else if (rs == SR_NOTFOUND) {
	    rs = SR_OK ;
	} /* end */
	return (rs >= 0) ? fhave : rs ;
} /* end subroutine (fsdirs_dirhave) */

int reader::procent(fsdir_ent *dep,int enl) noex {
    	int		rs ;
	int		fbreak = false ; /* return-value */
        cchar   	*enp = op->nbuf ;
	DEBPRINTF("ent\n") ;
	(void) dep ;
	if ((rs = procer(enp,enl)) > 0) ylikely {
	    if ((rs = checkuniq()) > 0) ylikely {
		if ((rs = loader()) > 0) ylikely {
		    fbreak = true ;
		}
	    }
	} /* end if (procer) */
	DEBPRINTF("mider rs=%d fbreak=%u\n",rs,uint(fbreak)) ;
        if ((rs == SR_NOENT) || (rs == SR_ACCESS)) {
            if (op->opts & FSDIRS_MNOENT) fbreak = true ;
            rs = SR_OK ;
        } /* end if */
	DEBPRINTF("ret rs=%d fbreak=%u\n",rs,fbreak) ;
        return (rs >= 0) ? fbreak : rs ;
} /* end method (reader::procent) */

int reader::procer(ccp enp,int enl) noex {
    	int		rs = SR_OK ;
	int		fproc = false ; /* return-value */
	DEBPRINTF("ent fn=%s\n",enp) ;
        if (hasNotDots(enp,enl)) {
	    int mlen ;
	    char *fnp ;
	    fproc = true ;
            if (op->prunearr) {
                fproc = (matstr(op->prunearr,enp,enl) < 0) ;
            } /* end */
            if (fproc) {
                if ((op->cdnlen > 0) && (op->bnbuf[op->cdnlen - 1] != '/')) {
                    op->bnbuf[op->cdnlen++] = '/' ;
                }
                fnp = op->bnbuf + op->cdnlen ;
                mlen = var.maxpathlen - op->cdnlen ;
                flen = intconv(strcpyw(fnp,enp,mlen) - fnp) ;
                if ((rs = uc_lstat(op->bnbuf,sbp)) >= 0) {
                    if (S_ISLNK(sbp->st_mode)) {
                        if (op->opts & FSDIRS_MFOLLOW) {
                            cint    llen = op->llen ;
                            cchar   *fn = op->bnbuf ;
                            char    *lbuf = op->lbuf ;
                            if ((rs = uc_readlink(fn,lbuf,llen)) >= 0) {
                                if (hasNotDots(lbuf,rs)) {
				    ustat se ;
                                    if ((rs = uc_stat(fn,&se)) >= 0) {
                                        *sbp = se ;
                                    } else if (rs == SR_NOENT) {
                                        rs = SR_OK ;
                                    }
                                } /* end if (not-dots) */
                            } /* end */
                        } /* end if (follow-option specified) */
                    } /* end if (is-link) */
		} else if (isPerm(rs)) {
		    DEBPRINTF("lstat() rs=%d\n",rs) ;
		    rs = SR_OK ;
                } /* end if (uc_lstat) */
            } /* end if (not pruned) */
        } /* end if */
	DEBPRINTF("ret rs=%d fproc=%u\n",rs,fproc) ;
	return (rs >= 0) ? fproc : rs ;
} /* end subruutine (reader::procer) */

int reader::checkuniq() noex {
    	cnullptr	np{} ;
    	int		rs = SR_OK ;
	int		fproc = true ;
        cbool		funiq = (op->opts & FSDIRS_MUNIQDIR) ;
	DEBPRINTF("ent\n") ;
        if (S_ISDIR(sbp->st_mode) && funiq) {
            con dev_t   dev = sbp->st_dev ;
            con ino_t   ino = sbp->st_ino ;
            if ((rs = fsdirs_dirhave(op,dev,ino,np)) > 0) {
                fproc = false ;
            } else if (rs == 0) {
                rs = fsdirs_diradd(op,dev,ino) ;
            } /* end if */
        } /* end if (directory-uniqueness check) */
	DEBPRINTF("ret rs=%d fproc=%u\n",rs,fproc) ;
	return (rs >= 0) ? fproc : rs ;
} /* end method (reader::checkuniq) */

int reader::loader() noex {
	cint		clen = op->cdnlen - op->bndlen + flen ;
    	int		rs = SR_OK ;
	int		fbreak = false ; /* return-value */
	DEBPRINTF("ent\n") ;
	cdnp = op->bnbuf + op->bndlen ;
        if (S_ISDIR(sbp->st_mode)) {
            ndir += 1 ;
            rs = fifostr_add(op->dqp,cdnp,clen) ;
        } /* end if (special handling for directories) */
	DEBPRINTF("mider rs=%d fbreak=%u\n",rs,fbreak) ;
	if (! fbreak) {
            fbreak = !!((op->opts & FSDIRS_MTYPE) == 0) ;
	} /* end */
	if (! fbreak) {
	    fbreak = isselected(sbp->st_mode) ;
	} /* end */
	DEBPRINTF("ret rs=%d fbreak=%u\n",rs,fbreak) ;
	return (rs >= 0) ? fbreak : rs ;
} /* end method (reader::loader) */

int reader::proceof() noex {
    	int		rs = SR_OK ;
	int		len = 0 ;
	DEBPRINTF("ent\n") ;
        op->fl.dir = false ;
        rs = fsdir_close(op->dirp) ;
        if ((op->bndlen > 0) && (op->bnbuf[op->bndlen - 1] != '/')) {
            op->bnbuf[op->bndlen++] = '/' ;
        } /* end if */
        while (rs >= 0) {
            cint mlen = var.maxpathlen - op->bndlen ;
            cdnp = op->bnbuf + op->bndlen ;
            if ((rs = fifostr_rem(op->dqp,cdnp,mlen)) >= 0) {
                len = rs ;
	    } else if (rs == SR_NOTFOUND) {
                cdnp = nullptr ;
                rs = SR_OK ;
                len = 0 ;
                op->fl.feof = true ;
                break ;
	    } else {
		break ;
            } /* end if */
            cdnp[len] = eos ; /* not needed? */
            op->cdnlen = op->bndlen + len ;
            if ((rs = fsdir_open(op->dirp,op->bnbuf)) >= 0) {
                op->fl.dir = true ;
		break ;
            } else if (isNotPresent(rs)) {
                rs = SR_OK ;
            } /* end if */
        } /* end while */
	DEBPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? SR_OK : rs ;
} /* end method (reader::proceof) */

bool reader::isselected(mode_t m) noex {
    	cint	ft = filetype(m) ;
	return btst(op->selset,ft) ;
} /* end method (reader::isselected) */

local int dirid_start(dirid *dip,dev_t dev,ino_t ino) noex {
	int		rs = SR_FAULT ;
	if (dip) ylikely {
	    rs = SR_OK ;
	    dip->dev = dev ;
	    dip->ino = ino ;
	} /* end */
	return rs ;
} /* end subroutine (dirid_start) */

local int dirid_finish(dirid *dip) noex {
	int		rs = SR_FAULT ;
	if (dip) ylikely {
	    rs = SR_OK ;
	} /* end */
	return rs ;
} /* end subroutine (dirid_finish) */

int fsdirs::open(cchar *dname,int fo) noex {
	return fsdirs_open(this,dname,fo) ;
} /* end method */

int fsdirs::prune(con mainv parr) noex {
	return fsdirs_prune(this,parr) ;
} /* end method */

int fsdirs::read(ustat *sbp,char *rbuf,int rlen) noex {
	return fsdirs_read(this,sbp,rbuf,rlen) ;
} /* end method */

void fsdirs::dtor() noex {
	if (cint rs = close ; rs < 0) {
	    ulogerror("fsdirs",rs,"fini-close") ;
	}
} /* end method (vecstr::dtor) */

fsdirs_co::operator int () noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case fsdirsmem_close:
	        rs = fsdirs_close(op) ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (fsdirs_co::operator) */

vars::operator int () noex {
    	int		rs ;
	if ((rs = bufsizeget(bufsize_mp)) >= 0) ylikely {
	    maxpathlen = rs ;
	    maxlinklen = (rs * MAXLINKLEN_MULT) ;
	} /* end */
    	return rs ;
} /* end method (vars::operator) */

local uint hashdirid(cvoid *vp,int vl) noex {
	uint		h = 0 ; /* return-value */
	ushort		*sa = (ushort *) vp ;
	h = h ^ ((sa[1] << 16) | sa[0]) ;
	h = h ^ ((sa[0] << 16) | sa[1]) ;
	if (vl > szof(uint)) {
	    h = h ^ ((sa[3] << 16) | sa[2]) ;
	    h = h ^ ((sa[2] << 16) | sa[3]) ;
	    if (vl > szof(ulong)) {
	        h = h ^ ((sa[5] << 16) | sa[4]) ;
	        h = h ^ ((sa[4] << 16) | sa[5]) ;
	        if (vl > (4*3)) {
	            h = h ^ ((sa[7] << 16) | sa[6]) ;
	            h = h ^ ((sa[6] << 16) | sa[7]) ;
	        }
	    }
	} /* end */
	return h ;
} /* end subroutine (hashdirid) */

local int cmpdirid(dirid *e1p,dirid *e2p,int len) noex {
	int64_t		d = int64_t(e1p->dev - e2p->dev) ;
	int		rc = 0 ;
	(void) len ;
	if (d == 0) {
	    d = (e1p->ino - e2p->ino) ;
	} /* end if */
	{
	    if (d > 0) {
		rc = +1 ;
	    } else if (d < 0) {
		rc = -1 ;
	    }
	} /* end block */
	return rc ;
} /* end subroutine (cmpdirid) */

local bool isPerm(int rs) noex {
    	return (rs == SR_PERM) ;
} /* end subroutine (isPerm) */


