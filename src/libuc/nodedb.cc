/* nodedb SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* magement for the NODE-DB file */
/* version %I% last-modified %G% */


/* revision history:

	= 2004-05-25, David A­D­ Morano
	This subroutine was adopted for use as the node-database
	reader.

	= 2013-04-20, David A­D­ Morano
	I was totally on drugs when I originally wrote this.  It was
	incredibly complicated.  It allowed for service entries to
	span multiple lines (like a service-entry file).  I must
	have been popping acid at the time.  This
	service-entry-spanning-muliple lines business was never
	used, so I got rid of it.  It all has to be and look so
	simple so that no errors are really possible.  This is often
	easier said than done, but when some complicated behavior
	is not needed (at all), then we get rid of it in favor of
	much simpler implementations.

*/

/* Copyright © 2004,2013 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Object:
	nodedb

	Description:
	This object manages access to one or more NODE-DB files.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/stat.h>		/* POSIX® */
#include	<netdb.h>		/* POSIX® */
#include	<ctime>			/* CSTD */
#include	<climits>		/* CSTD |UCHAR_MAX| + |CHAR_BIT| */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<bufsizeget.h>		/* LIBUC */
#include	<fieldterms.h>		/* LIBUC */
#include	<field.h>		/* LIBUC */
#include	<vecobj.h>		/* LIBUC */
#include	<hdb.h>			/* LIBUC */
#include	<mkchar.h>		/* LIBUC */
#include	<mkpathx.h>		/* LIBUC */
#include	<sfx.h>			/* LIBUC |sfcontent(3uc)| */
#include	<mkpathrooted.h>	/* LIBUC */
#include	<char.h>		/* LIBUC */
#include	<isnot.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */

#include	"nodedb.h"

#pragma		GCC dependency		"mod/libutil.ccm"
#pragma		GCC dependency		"mod/ucstream.ccm"

import libutil ;			/* lenstr(3u)| */
import ucstream ;

/* local defines */

#define	ND_INTCHECK	60		/* file check interval (seconds) */
#define	ND		nodedb
#define	ND_C		nodedb_cur
#define	ND_E		nodedb_ent
#define	ND_F		nodedb_file
#define	ND_K		nodedb_keyname
#define	ND_IE		nodedb_ie

#define	UCS		ucstream

#define	SE		svcentry
#define	SE_KEY		svcentry_key

#define	NODEDB_KA	szof(char *(*)[2])
#define	NODEDB_BO(v)	\
	((NODEDB_KA - ((v) % NODEDB_KA)) % NODEDB_KA)

#define	ARGSMULT	4		/* args-buffer mulitplier */
#define	LINEBUFMULT	4		/* line-buffer multiplier */

#define	KEYALIGNMENT	szof(char *(*)[2])


/* imported namespaces */

using std::nothrow ;			/* constant */


/* local typedefs */

typedef cchar		*(*keytabp)[2] ;


/* external subroutines */


/* external variables */


/* local structures */

struct nodedb_file {
	cchar		*fname ;
	time_t		timod ;
	size_t		fsize ;
	ino_t		ino ;
	dev_t		dev ;
} ; /* end struct */

struct nodedb_keyname {
	cchar		*kname ;
	int		count ;
} ; /* end struct */

struct nodedb_ie {
	cchar		*(*keys)[2] ;
	cchar		*svc ;
	cchar		*clu ;
	cchar		*sys ;
	char		*a ;			/* allocation */
	int		nkeys ;			/* number of keys */
	int		tsize ;			/* total size */
	int		fi ;			/* file index */
} ; /* end struct */

struct lineinfo_field {
	cchar		*fp ;
	int		fl ;
} ; /* end struct */

struct lineinfo {
	lineinfo_field	f[3] ;
} ; /* end struct */

struct svcentry {
	vecobj		keys ;
	cchar		*svc ;
	cchar		*clu ;
	cchar		*sys ;
	char		*a ;
} ; /* end struct */

struct svcentry_key {
	cchar		*kname ;
	cchar		*args ;
	int		kl ;
	int		al ;
} ;

namespace {
    struct vars {
	int		maxhostlen ;
	int		lineslen ;
	int		entbuflen ;
	operator int () noex ;
    } ; /* end struct (vars) */
} /* end namespace */


/* forward references */

local int	mkinit() noex ;
local int	mkterms() noex ;

template<typename ... Args>
local inline int nodedb_ctor(nodedb *op,Args ... args) noex {
	cnullptr	np{} ;
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = SR_NOMEM ;
	    op->checktime = 0 ;
	    op->magval = 0 ;
	    op->cursors = 0 ;
	    if ((op->filep = new(nothrow) vecobj) != np) ylikely {
	        if ((op->entsp = new(nothrow) hdb) != np) ylikely {
		    rs = SR_OK ;
		} /* end if (new-vecobj) */
		if (rs < 0) {
		    delete op->filep ;
		    op->filep = nullptr ;
		} /* end if (error) */
	    } /* end if (new-vecobj) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (nodedb_ctor) */

local int nodedb_dtor(nodedb *op) noex {
	int		rs = SR_OK ;
	if (op->entsp) ylikely {
	    delete op->entsp ;
	    op->entsp = nullptr ;
	}
	if (op->filep) ylikely {
	    delete op->filep ;
	    op->filep = nullptr ;
	}
	return rs ;
} /* end subroutine (nodedb_dtor) */

template<typename ... Args>
local inline int nodedb_magic(nodedb *op,Args ... args) noex {
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = (op->magval == NODEDB_MAGIC) ? SR_OK : SR_NOTOPEN ;
	}
	return rs ;
} /* end subroutine (nodedb_magic) */

local int	nodedb_fileadder(nodedb *op,cchar *fname) noex ;
local int	nodedb_filefins(nodedb *) noex ;
local int	nodedb_entfins(nodedb *) noex ;
local int	nodedb_fileparse(nodedb *,int) noex ;
local int	nodedb_fileparser(nodedb *,ND_F *,int) noex ;
local int	nodedb_fileparserd(ND *,UCS *,char *,int,int) noex ;
local int	nodedb_fileparseln(nodedb *,int,cchar *,int) noex ;
local int	nodedb_filedump(nodedb *,int) noex ;
local int	nodedb_filedel(nodedb *,int) noex ;
local int	nodedb_addentry(nodedb *,int,SE *) noex ;
local int	nodedb_checkfiles(nodedb *,time_t) noex ;

local int	file_start(ND_F *,cchar *) noex ;
local int	file_finish(ND_F *) noex ;

local int	ientry_start(ND_IE *,int,SE *) noex ;
local int	ientry_finish(ND_IE *) noex ;

local int	svcentry_start(SE *,lineinfo *) noex ;
local int	svcentry_addkey(SE *,cchar *,int,cchar *,int) noex ;
local int	svcentry_finish(SE *) noex ;

local int	entry_load(NODEDB_ENT *,char *,int,ND_IE *) noex ;

extern "C" {
    local int	vcmpfn(cvoid **,cvoid **) noex ;
} /* end extern (C) */


/* local variables */

/* all white-space, pound ('#'), colon (':'), equal ('='), and comma (',') */
static char		fterms[fieldterms_termsize] ;

/* argument field terminators (pound '#' and comma ',') */
static char 		saterms[fieldterms_termsize] ;

static vars		var ;


/* exported variables */


/* exported subroutines */

int nodedb_open(ND *op,cchar *fname) noex {
	cnullptr	np{} ;
	int		rs ;
	if ((rs = nodedb_ctor(op,fname)) >= 0) ylikely {
	    rs = SR_INVALID ;
	    if (fname[0]) ylikely {
		static cint	rsi = mkinit() ;
		if ((rs = rsi) >= 0) ylikely {
		    vecobj	*flp = op->filep ;
	            cint	vsz = szof(ND_F) ;
		    cint	vn = NODEDB_NFILES ;
	            cint	vo = VECOBJ_OREUSE ;
	            if ((rs = flp->start(vsz,vn,vo)) >= 0) ylikely {
		        hdb	*elp = op->entsp ;
			cint	hn = NODEDB_DEFENTS ;
	                if ((rs = hdb_start(elp,hn,0,np,np)) >= 0) {
		    	    op->entbuflen = var.entbuflen ;
	                    op->checktime = getustime ;
	                    op->magval = NODEDB_MAGIC ;
	                    if (fname && fname[0]) {
	                        rs = nodedb_fileadd(op,fname) ;
	                        if (rs < 0) {
	                            op->magval = 0 ;
	                        } /* end if (error) */
	                    } /* end if (had an optional file) */
	                    if (rs < 0) {
	                        hdb_finish(op->entsp) ;
			    } /* end if (error) */
	                } /* end if (entries) */
	                if (rs < 0) {
	                    vecobj_finish(op->filep) ;
			} /* end if (error) */
	            } /* end if (files) */
		} /* end if (mkinit) */
	    } /* end if (valid) */
	    if (rs < 0) {
		nodedb_dtor(op) ;
	    } /* end if (error) */
	} /* end if (nodedb_ctor) */
	return rs ;
} /* end subroutine (nodedb_open) */

int nodedb_close(ND *op) noex {
	int		rs ;
	int		rs1 ;
	if ((rs = nodedb_magic(op)) >= 0) ylikely {
	    {
	        rs1 = nodedb_entfins(op) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    {
	        rs1 = nodedb_filefins(op) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    if (op->entsp) ylikely {
	        rs1 = hdb_finish(op->entsp) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    if (op->filep) ylikely {
	        rs1 = vecobj_finish(op->filep) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    {
	        rs1 = nodedb_dtor(op) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    op->magval = 0 ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (nodedb_close) */

int nodedb_fileadd(ND *op,cchar *fname) noex {
	int		rs ;
	int		rs1 ;
	int		rc = 0 ;
	if ((rs = nodedb_magic(op,fname)) >= 0) ylikely {
	    rs = SR_INVALID ;
	    if (fname[0]) ylikely {
		if (char *tbuf ; (rs = lm_mp(&tbuf)) >= 0) ylikely {
		    if ((rs = mkpathrooted(tbuf,fname)) >= 0) ylikely {
		        rs = nodedb_fileadder(op,tbuf) ;
		        rc = rs ;
	            } /* end if (mkpathrooted) */
		    rs1 = lm_free(tbuf) ;
		    if (rs >= 0) rs = rs1 ;
		} /* end if (m-a-f) */
	    } else {
		rs = nodedb_fileadder(op,fname) ;
		rc = rs ;
	    } /* end if (valid) */
	} /* end if (magic) */
	return (rs >= 0) ? rc : rs ;
} /* end subroutine (nodedb_fileadd) */

int nodedb_curbegin(ND *op,nodedb_cur *curp) noex {
	int		rs ;
	if ((rs = nodedb_magic(op,curp)) >= 0) ylikely {
	    rs = SR_NOMEM ;
	    curp->i = -1 ;
	    if ((curp->ecp = new(nothrow) hdb_cur) != nullptr) ylikely {
	        if ((rs = hdb_curbeg(op->entsp,curp->ecp)) >= 0) {
	            op->cursors += 1 ;
	        }
		if (rs < 0) {
		    delete curp->ecp ;
		    curp->ecp = nullptr ;
		} /* end if (error) */
	    } /* end if (new-hdb_cur) */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (nodedb_curbegin) */

int nodedb_curend(ND *op,nodedb_cur *curp) noex {
	int		rs ;
	if ((rs = nodedb_magic(op,curp)) >= 0) ylikely {
	    curp->i = -1 ;
	    if ((rs = hdb_curend(op->entsp,curp->ecp)) >= 0) ylikely {
		delete curp->ecp ;
		curp->ecp = nullptr ;
	        op->cursors -= 1 ;
	    }
	} /* end if (magic) */
	return rs ;
} /* end subroutine (nodedb_curend) */

int nodedb_curenum(ND *op,ND_C *curp,ND_E *ep,char *ebuf,int elen) noex {
	int		rs ;
	int		svclen = 0 ;
	if ((rs = nodedb_magic(op,curp)) >= 0) ylikely {
	    hdb_dat	key{} ;
	    hdb_dat	val{} ;
	    hdb_cur	*ecp = curp->ecp ;
	    if ((rs = hdb_curenum(op->entsp,ecp,&key,&val)) >= 0) ylikely {
	        ND_IE	*iep = (ND_IE *) val.buf ;
	        if (ep && ebuf) {
	            rs = entry_load(ep,ebuf,elen,iep) ;
	            svclen = rs ;
	        } else {
	            svclen = lenstr(iep->svc) ;
	        }
	    } /* end if (had an entry) */
	} /* end if (magic) */
	return (rs >= 0) ? svclen : rs ;
} /* end subroutine (nodedb_curenum) */

int nodedb_fetch(ND *op,cc *svcbuf,ND_C *curp,
		ND_E *ep,char *ebuf,int elen) noex {
	int		rs ;
	int		svclen = 0 ;
	if ((rs = nodedb_magic(op,curp)) >= 0) ylikely {
	    hdb_dat	key ;
	    hdb_dat	val{} ;
	    hdb_cur	*ecp = curp->ecp ;
	    key.buf = svcbuf ;
	    key.len = lenstr(svcbuf) ;
	    if ((rs = hdb_fetch(op->entsp,key,ecp,&val)) >= 0) {
	        ND_IE	*iep = (ND_IE *) val.buf ;
	        if (ep && ebuf) {
	            rs = entry_load(ep,ebuf,elen,iep) ;
	            svclen = rs ;
	        } else {
	            svclen = lenstr(iep->svc) ;
	        }
	    } /* end if (hdb_fetch) */
	} /* end if (magic) */
	return (rs >= 0) ? svclen : rs ;
} /* end subroutine (ND_Fetch) */

int nodedb_check(ND *op) noex {
	int		rs ;
	if ((rs = nodedb_magic(op)) >= 0) ylikely {
	    if (op->cursors == 0) {
	        custime		dt = getustime ;
	        if ((dt - op->checktime) > ND_INTCHECK) {
	            rs = nodedb_checkfiles(op,dt) ;
	        }
	    }
	} /* end if (magic) */
	return rs ;
} /* end subroutine (nodedb_check) */


/* private subroutines */

local int nodedb_fileadder(NODEDB *op,cchar *fname) noex {
	int		rs ;
	if (ND_F fe{} ; (rs = file_start(&fe,fname)) >= 0) ylikely {
	    vecobj	*flp = op->filep ;
	    vecobj_vcf	vcf = vecobj_vcf(vcmpfn) ;
	    cint	rsn = SR_NOTFOUND ;
	    if ((rs = flp->search(&fe,vcf,nullptr)) == rsn) {
	        if ((rs = flp->add(&fe)) >= 0) {
	            cint	fi = rs ;
	            rs = nodedb_fileparse(op,fi) ;
	            if (rs < 0) {
	                nodedb_filedel(op,fi) ;
	            } /* end if (error) */
	        } /* end if (vecobj_add) */
	    } /* end if (vecobj_search) */
	    if (rs < 0) {
	        file_finish(&fe) ;
	    } /* end if (error) */
	} /* end if (file-start) */
	return rs ;
} /* end subroutine (nodedb_fileadder) */

local int nodedb_filefins(ND *op) noex {
	vecobj		*flp = op->filep ;
	int		rs = SR_OK ;
	int		rs1 ;
	void		*vp{} ;
	for (int i = 0 ; flp->get(i,&vp) >= 0 ; i += 1) {
	    ND_F	*fep = (ND_F *) vp ;
	    if (vp) {
	        rs1 = file_finish(fep) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	} /* end for */
	return rs ;
} /* end subroutine (nodedb_filefins) */

local int nodedb_checkfiles(ND *op,time_t daytime) noex {
	vecobj		*flp = op->filep ;
	int		rs = SR_OK ;
	int		c_changed = 0 ;
	void		*vp{} ;
	for (int i = 0 ; flp->get(i,&vp) >= 0 ; i += 1) {
	    if (vp) {
		ND_F	*fep = (ND_F *) vp ;
		if (ustat sb ; (rs = u_stat(fep->fname,&sb)) >= 0) {
	            if (sb.st_mtime > fep->timod) {
	                c_changed += 1 ;
	                nodedb_filedump(op,i) ;
	                rs = nodedb_fileparse(op,i) ;
		    }
		} else if (isNotPresent(rs)) {
		    rs = SR_OK ;
	        } /* end if (u_stat) */
	    }
	    if (rs < 0) break ;
	} /* end for (looping through files) */
	op->checktime = daytime ;
	return (rs >= 0) ? c_changed : rs ;
} /* end subroutine (nodedb_checkfiles) */

local int nodedb_fileparse(ND *op,int fi) noex {
	vecobj		*flp = op->filep ;
	int		rs ;
	int		c = 0 ;
	if (void *vp{} ; (rs = flp->get(fi,&vp)) >= 0) {
	    rs = SR_NOTFOUND ;
	    if (vp) {
		ND_F	*fep = (ND_F *) vp ;
	        rs = nodedb_fileparser(op,fep,fi) ;
		c = rs ;
	        if (rs < 0) {
	            nodedb_filedump(op,fi) ;
	        } /* end if (error) */
	    } /* end if (non-null) */
	} /* end if (vector_get) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (nodedb_fileparse) */

local int nodedb_fileparser(ND *op,ND_F *fep,int fi) noex {
    	cint		lsz = var.lineslen ;
	int		rs ;
	int		rs1 ;
	int		c = 0 ;
	if (char *lbuf ; (rs = lm_mall(lsz,&lbuf)) >= 0) {
	    cint	llen = rs ;
	    if (ucstream nf ; (rs = nf.open(fep->fname,"r")) >= 0) {
	        if (ustat sb ; (rs = nf.stat(&sb)) >= 0) {
		    rs = SR_ISDIR ;
	            if (S_ISREG(sb.st_mode)) {
	                if (fep->timod < sb.st_mtime) {
	                    fep->dev = sb.st_dev ;
	                    fep->ino = sb.st_ino ;
	                    fep->timod = sb.st_mtime ;
	                    fep->fsize = size_t(sb.st_size) ;
			    rs = nodedb_fileparserd(op,&nf,lbuf,llen,fi) ;
			    c += rs ;
			} /* end if */
	            } /* end if (regular file) */
	        } /* end if (ucstream_stat) */
	        rs1 = nf.close ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (ucstream) */
	    rs1 = lm_free(lbuf) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (nodedb_fileparser) */

local int nodedb_fileparserd(ND *op,UCS *nfp,char *lp,int ll,int fi) noex {
	cnullptr	np{} ;
    	int		rs ;
	int		c = 0 ;
	while ((rs = nfp->readlns(lp,ll,-1,np)) > 0) {
	    cchar	*cp ;
	    if (int cl ; (cl = sfcontent(lp,rs,&cp)) > 0) {
		rs = nodedb_fileparseln(op,fi,cp,cl) ;
		c += rs ;
	    }
	    if (rs < 0) break ;
	} /* end while */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (nodedb_fileparserd) */

local int nodedb_fileparseln(ND *op,int fi,cchar *lp,int ll) noex {
    	cint		alen = (var.maxhostlen * ARGSMULT) ;
	int		rs ;
	int		rs1 ;
	int		f_ent = false ;
	if (char *abuf ; (rs = lm_mall((alen + 1),&abuf)) >= 0) {
	    SE		se ; /* used multiple blocks below */
	    lineinfo	li{} ;
	    int		c_field = 0 ;
	    if (field fsb ; (rs = fsb.start(lp,ll)) >= 0) {
	        cchar	*fp{} ;
	        for (int fl ; (fl = fsb.get(fterms,&fp)) >= 0 ; ) {
	            if ((c_field == 0) && (fl == 0)) break ;
	            if ((c_field < 3) && (fsb.term == ':')) {
	                li.f[c_field].fp = fp ;
	                li.f[c_field].fl = fl ;
	            }
	            if ((c_field >= 3) && (fl > 0)) {
	                cchar	*kp = fp ;
	                int	kl = fl ;
	                int	al ;
	                if (! f_ent) {
	                    rs = svcentry_start(&se,&li) ;
	                    f_ent = (rs >= 0) ;
	                    if (rs < 0) break ;
	                }
	                abuf[0] = '\0' ;
	                al = 0 ;
	                if (fsb.term == '=') {
	                    al = fsb.srvarg(saterms,abuf,alen) ;
	                }
	                if ((rs >= 0) && f_ent) {
	                    rs = svcentry_addkey(&se,kp,kl,abuf,al) ;
	                }
	            } /* end if (handling key-value pair) */
	            c_field += 1 ;
	            if (fsb.term == '#') break ;
	            if (rs < 0) break ;
	        } /* end for (fields) */
	        rs1 = fsb.finish ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end if (field) */
	    if (rs >= 0) {
	        if ((! f_ent) && (c_field > 0) && (li.f[0].fl > 0)) {
	            rs = svcentry_start(&se,&li) ;
	            f_ent = (rs >= 0) ;
	        }
	    }
	    if ((rs >= 0) && f_ent) {
	        rs = nodedb_addentry(op,fi,&se) ;
	        svcentry_finish(&se) ;
	    } /* end if (adding previous entry) */
	    rs = lm_rsfree(rs,abuf) ;
	} /* end if (m-a-f) */
	return (rs >= 0) ? f_ent : rs ;
} /* end subroutine (nodedb_fileparseln) */

local int nodedb_addentry(ND *op,int fi,SE *sep) noex {
	int		rs = SR_FAULT ;
	if (sep) {
	    cint	sz = szof(ND_IE) ;
	    if (void *vp ; (rs = lm_mall(sz,&vp)) >= 0) {
	        ND_IE	*iep = (ND_IE *) vp ;
	        if ((rs = ientry_start(iep,fi,sep)) >= 0) {
	            hdb_dat	key ;
	            hdb_dat	val ;
	            key.buf = iep->svc ;
	            key.len = lenstr(iep->svc) ;
	            val.buf = iep ;
	            val.len = szof(ND_IE) ;
	            rs = hdb_store(op->entsp,key,val) ;
	            if (rs < 0) {
	                ientry_finish(iep) ;
		    } /* end if (error) */
	        } /* end if (ientry-start) */
	        if (rs < 0) {
	            lm_free(iep) ;
		} /* end if (error) */
	    } /* end if (memory-acquire) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (nodedb_addentry) */

local int nodedb_filedump(ND *op,int fi) noex {
	hdb		*elp = op->entsp ;
	int		rs ;
	int		rs1 ;
	int		c = 0 ;
	if (hdb_cur cur ; (rs = hdb_curbeg(elp,&cur)) >= 0) {
	    hdb_dat	key ;
	    hdb_dat	val ;
	    while (hdb_curenum(elp,&cur,&key,&val) >= 0) {
	        ND_IE	*iep = (ND_IE *) val.buf ;
	        if ((iep->fi == fi) || (fi < 0)) {
	            c += 1 ;
		    {
	                rs1 = hdb_curdel(elp,&cur,0) ;
	                if (rs >= 0) rs = rs1 ;
		    }
		    {
	                rs1 = ientry_finish(iep) ;
	                if (rs >= 0) rs = rs1 ;
		    }
		    {
	                rs1 = lm_free(iep) ;
	                if (rs >= 0) rs = rs1 ;
		    }
	        } /* end if (found matching entry) */
	    } /* end while (looping through entries) */
	    rs1 = hdb_curend(elp,&cur) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (cursor) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (nodedb_filedump) */

local int nodedb_filedel(ND *op,int fi) noex {
	vecobj		*flp = op->filep ;
	int		rs ;
	int		rs1 ;
	if (void *vp{} ; (rs = flp->get(fi,&vp)) >= 0) {
	    if (vp) {
		{
	            ND_F	*fep = (ND_F *) vp ;
	            rs1 = file_finish(fep) ;
	            if (rs >= 0) rs = rs1 ;
		}
		{
	            rs1 = flp->del(fi) ;
	            if (rs >= 0) rs = rs1 ;
		}
	    } /* end if (non-null) */
	} /* end if (vecob_get) */
	return rs ;
} /* end subroutine (nodedb_filedel) */

local int nodedb_entfins(ND *op) noex {
	return nodedb_filedump(op,-1) ;
} /* end subroutine (nodedb_entfins) */

local int file_start(ND_F *fep,cchar *fname) noex {
	int		rs = SR_FAULT ;
	if (fep && fname) ylikely {
	    rs = SR_INVALID ;
	    memclear(fep) ;
	    if (fname[0]) ylikely {
	        if (cchar *cp ; (rs = lm_strw(fname,-1,&cp)) >= 0) ylikely {
	            fep->fname = cp ;
	        }
	    } /* end if (valid) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (file_start) */

local int file_finish(ND_F *fep) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (fep) {
	    rs = SR_OK ;
	    if (fep->fname) {
		void *vp = voidp(fep->fname) ;
	        rs1 = lm_free(vp) ;
	        if (rs >= 0) rs = rs1 ;
	        fep->fname = nullptr ;
	    }
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (file_finish) */

local int ientry_start(ND_IE *iep,int fi,SE *sep) noex {
	int		rs = SR_FAULT ;
	int		c = 0 ;
	if (iep && sep) {
	    vecobj	*klp = &sep->keys ;
	    rs = SR_INVALID ;
	    memclear(iep) ;
	    /* basic checks on input data */
	    if (sep->svc && sep->svc[0]) {
	        iep->fi = fi ;
		/* OK to continue */
	        if ((rs = klp->count) >= 0) {
	            SE_KEY	*kep ;
	            int		sz = 0 ;
	            void	*vp{} ; /* used-mulitple */
	            iep->nkeys = rs ;
	            c = rs ; /* <- return value */
		    /* find the size to allocate (everything) */
	            sz += ((c + 1) * 2 * szof(char *)) ;
	            for (int i = 0 ; klp->get(i,&vp) >= 0 ; i += 1) {
			kep = (SE_KEY *) vp ;
	                if (vp) {
	                    if (kep->kname) sz += kep->kl ;
	                    sz += 1 ;
	                    if (kep->args) sz += kep->al ;
	                    sz += 1 ;
	                } /* end if (non-null) */
	            } /* end for */
		    for (int i = 0 ; i < 3 ; i += 1) {
			cchar	*cp{} ;
	                switch (i) {
	                case 0:
	                    cp = sep->svc ;
	                    break ;
	                case 1:
	                    cp = sep->clu ;
	                    break ;
	                case 2:
	                    cp = sep->sys ;
	                    break ;
	                } /* end switch */
	                sz += (lenstr(cp) + 1) ;
	            } /* end for */
		    /* allocate */
	            iep->tsize = sz ;
	            if ((rs = lm_mall(sz,&vp)) >= 0) {
	                int	j = 0 ;
	                cchar	*(*keys)[2] = keytabp(vp) ;
	                char	*bp = charp(vp) ;
	                iep->a = charp(vp) ;
	                iep->keys = keys ;
	                bp += ((c + 1) * 2 * szof(char *)) ;
			/* copy over the key-table w/ strings */
	                for (int i = 0 ; klp->get(i,&vp) >= 0 ; i += 1) {
	                    if (vp) {
			        kep = (SE_KEY *) vp ;
	                        if (kep->kname) {
	                            keys[j][0] = bp ;
	                            bp = strcpyw(bp,kep->kname,kep->kl) ;
	                            keys[j][1] = bp++ ;
	                            if (kep->args) {
					cchar	*ap = kep->args ;
	                                keys[j][1] = bp ;
	                                bp = (strcpyw(bp,ap,kep->al) + 1) ;
	                            }
	                            j += 1 ;
				}
	                    } /* end if (non-null) */
	                } /* end for */
	                keys[j][0] = nullptr ;
	                keys[j][1] = nullptr ;
			/* copy over the other stuff */
	                for (int i = 0 ; i < 3 ; i += 1) {
	                    cchar	*cp{} ;
	                    switch (i) {
	                    case 0:
	                        iep->svc = bp ;
	                        cp = sep->svc ;
	                        break ;
	                    case 1:
	                        iep->clu = bp ;
	                        cp = sep->clu ;
	                        break ;
	                    case 2:
	                        iep->sys = bp ;
	                        cp = sep->sys ;
	                        break ;
	                    } /* end switch */
	                    bp = (strcpyw(bp,cp,-1) + 1) ;
	                } /* end for */
	            } else {
	                iep->svc = nullptr ;
	            } /* end if (m-a) */
	        } /* end if (vecobj_count) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (ientry_start) */

local int ientry_finish(ND_IE *iep) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (iep) ylikely {
	    rs = SR_OK ;
	    if (iep->a) ylikely {
	        rs1 = lm_free(iep->a) ;
	        if (rs >= 0) rs = rs1 ;
	        iep->a = nullptr ;
	    }
	    iep->svc = nullptr ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (ientry_finish) */

local int svcentry_start(SE *sep,lineinfo *lip) noex {
	int		rs = SR_FAULT ;
	if (sep && lip) {
	    int		sz = 0 ;
	    memclear(sep) ;
	    for (int i = 0 ; i < 3 ; i += 1) {
	        int	cl = lip->f[i].fl ;
	        cchar	*cp = lip->f[i].fp ;
	        if (cl < 0) cl = lenstr(cp) ;
	        sz += (cl + 1) ;
	    } /* end for */
	    if (char *bp ; (rs = lm_mall(sz,&bp)) >= 0) {
	        cint	ksize = szof(SE_KEY) ;
	        sep->a = bp ;
	        for (int i = 0 ; i < 3 ; i += 1) {
	            switch (i) {
	            case 0:
	                sep->svc = bp ;
	                break ;
	            case 1:
	                sep->clu = bp ;
	                break ;
	            case 2:
	                sep->sys = bp ;
	                break ;
	            } /* end switch */
	            bp = (strcpyw(bp,lip->f[i].fp,lip->f[i].fl) + 1) ;
	        } /* end for */
		/* prepare for arguments */
		cint	vn = 5 ;
		cint	vo = VECOBJ_OORDERED ;
	        rs = vecobj_start(&sep->keys,ksize,vn,vo) ;
	        if (rs < 0) {
	            lm_free(sep->a) ;
	            sep->a = nullptr ;
	        } /* end if (error handling) */
	    } else {
	        sep->svc = nullptr ;
	    }
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (svcentry_start) */

/* add a key to this entry */
local int svcentry_addkey(SE *sep,cc *kp,int kl,cc *ap,int al) noex {
	int		rs = SR_FAULT ;
	int		sz = 0 ;
	if (sep && kp) {
	    rs = SR_INVALID ;
 	    if ((kl != 0) && kp[0]) {
	        if (kl < 0) kl = lenstr(kp) ;
	        sz += (kl + 1) ;
	        if (ap != nullptr) {
	            if (al < 0) al = lenstr(ap) ;
	            sz += (al + 1) ;
	        } else {
	            sz += 1 ;
	        }
		if (char *bp ; (rs = lm_mall(sz,&bp)) >= 0) {
	            SE_KEY	key{} ;
		    /* copy over (load) the key-name */
	            key.kname = bp ;
	            bp = (strcpyw(bp,kp,kl) + 1) ;
	            key.kl = kl ;
		    /* copy over (load) the arguments (if any) */
	            key.args = bp ;
	            key.al = 0 ;
	            if (ap) {
	                bp = (strcpyw(bp,ap,al) + 1) ;
	                key.al = al ;
	            } else {
	                *bp++ = '\0' ;
	            }
		    /* add the key object to the key-list */
	            rs = vecobj_add(&sep->keys,&key) ;
	            if (rs < 0) {
	                if (key.kname) {
			    void *vp = voidp(key.kname) ;
	                    lm_free(vp) ;
	                    key.kname = nullptr ;
	                    key.args = nullptr ;
	                }
	            } /* end if (error handling) */
	        } /* end if (m-a) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (svcentry_addkey) */

local int svcentry_finish(SE *sep) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	if (sep) {
	    rs = SR_OK ;
	    if (sep->svc) {
	        vecobj	*klp = &sep->keys ;
	        void	*vp{} ;
	        for (int i = 0 ; klp->get(i,&vp) >= 0 ; i += 1) {
	    	    SE_KEY	*kep = (SE_KEY *) vp ;
	            if (vp) {
	                if (kep->kname) {
			    vp = voidp(kep->kname) ;
	                    rs1 = lm_free(vp) ;
	                    if (rs >= 0) rs = rs1 ;
	                }
	            }
	        } /* end for */
	        {
	            rs1 = vecobj_finish(&sep->keys) ;
	            if (rs >= 0) rs = rs1 ;
	        }
	        {
	            rs1 = lm_free(sep->a) ;
	            if (rs >= 0) rs = rs1 ;
		    sep->a = nullptr ;
	        }
	        sep->svc = nullptr ;
	    } /* end if (non-null) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (svcentry_finish) */

local int entry_load(ND_E *ep,char *ebuf,int elen,ND_IE *iep) noex {
	cint		bo = NODEDB_BO((ulong) ebuf) ;
	int		rs = SR_OK ;
	int		svclen = 0 ;
	if (iep->tsize <= (elen - bo)) {
	    cint	kal = (iep->nkeys + 1) * 2 * szof(char *) ;
	    cchar	*(*keys)[2] = (cchar *(*)[2]) (ebuf + bo) ;
	    char	*bp ;
	    bp = charp(ebuf + bo + kal) ;
	    /* copy in the nodename */
	    ep->svc = bp ;
	    bp = (strcpyw(bp,iep->svc,-1) + 1) ;
	    svclen = intconv(bp - ep->svc - 1) ;
	    /* copy in the clustername */
	    ep->clu = bp ;
	    if (iep->clu) {
	        bp = (strcpyw(bp,iep->clu,-1) + 1) ;
	    } else {
	        *bp++ = eos ;
	    } /* end */
	    /* copy in the systemname */
	    ep->sys = bp ;
	    if (iep->sys) {
	        bp = (strcpyw(bp,iep->sys,-1) + 1) ;
	    } else {
	        *bp++ = eos ;
	    } /* end */
	    /* copy in the key=values */
	    {
		int	i{} ; /* used-afterwards */
	        for (i = 0 ; i < iep->nkeys ; i += 1) {
	            keys[i][0] = bp ;
	            bp = (strcpyw(bp,iep->keys[i][0],-1) + 1) ;
	            if (iep->keys[i][1] != nullptr) {
	                keys[i][1] = bp ;
	                bp = (strcpyw(bp,iep->keys[i][1],-1) + 1) ;
	            } else {
	                keys[i][1] = nullptr ;
	            } /* end */
	        } /* end for */
	        keys[i][0] = nullptr ;
	        keys[i][1] = nullptr ;
	    } /* end block */
	    ep->keys = keys ;
	    ep->fi = iep->fi ;
	    ep->nkeys = iep->nkeys ;
	    ep->esize = iep->tsize ;
	} else {
	    rs = SR_OVERFLOW ;
	} /* end if (error) */
	return (rs >= 0) ? svclen : rs ;
} /* end subroutine (entry_load) */

local int mkterms() noex {
	int		rs ;
	if ((rs = fieldterms(fterms,false,'\b','\t','\v','\f',' ')) >= 0) {
	    if ((rs = fieldterms(fterms,true,'#',',',':','=')) >= 0) {
		rs = fieldterms(saterms,false,'#') ;
	    }
	} /* end */
	return rs ;
} /* end subroutine (mkterms) */

vars::operator int () noex {
    	int		rs ;
	if ((rs = bufsizeget(bufsize_hostname)) >= 0) {
	    maxhostlen = rs ;
	    if ((rs = bufsizeget(bufsize_ml)) >= 0) {
		lineslen = ((rs + 1) * LINEBUFMULT) ;
	        if ((rs = bufsizeget(bufsize_nn)) >= 0) {
		    entbuflen = (rs * NODEDB_ENTLENMULT) ;
		}
	    }
	} /* end */
	return rs ;
} /* end method (vars::operator) */

local int mkinit() noex {
    	int		rs ;
	if ((rs = var) >= 0) {
	    rs = mkterms() ;
	} /* end */
	return rs ;
} /* end subroutine (mkinit) */

local int cmpfne(ND_F *e1p,ND_F *e2p) noex {
	int		rc = 0 ;
	cchar		*s1 = e1p->fname ;
	cchar		*s2 = e2p->fname ;
	{
	    cint	ch1 = mkchar(*s1) ;
	    cint	ch2 = mkchar(*s2) ;
	    if ((rc = (ch1 - ch2)) == 0) {
		rc = cmpstr(s1,s2) ;
	    }
	} /* end */
	return rc ;
} /* end subroutine (cmpfne) */

local int vcmpfn(cvoid **v1pp,cvoid **v2pp) noex {
	ND_F		*e1p = (ND_F *) *v1pp ;
	ND_F		*e2p = (ND_F *) *v2pp ;
	int		rc = 0 ;
	if (e1p || e2p) {
	    rc = +1 ;
	    if (e1p) {
		rc = -1 ;
	        if (e2p) {
		    rc = cmpfne(e1p,e2p) ;
	        }
	    }
	} /* end */
	return rc ;
} /* end subroutine (vcmpfn) */


