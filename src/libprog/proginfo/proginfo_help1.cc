/* proginfo_help MODULE (implementation) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* print out a help file if we have one */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

/* revision history:

	= 1998-11-01, David A­D­ Morano
	The subroutine was written to get some common code for the
	printing of help files.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	piprhelp

	Description:
	This subroutine will search for a program helpfile and print
	it out (by default to STDOUT).  A root filename is supplied
	(usually 'help') but along with a program root.  The
	"standard" places within the program root directory tree
	are scanned for the help file.

	Synopsis:
	int piprhelp(PI *pip,cchar *sn,cchar *hfname) noex

	Arguments:
	pip		program root directory path
	sn		program search name
	hfname		program help filename

	Returns:
	>=0		OK
	<0		error (system-return)

*******************************************************************************/

module ;

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<new>			/* C++STD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ucmem.h>		/* LIBUC */
#include	<ucopen.h>		/* LIBUC */
#include	<ucdesc.h>		/* LIBUC */
#include	<ucfileop.h>		/* LIBUC */
#include	<ucstream.hh>		/* LIBUC */
#include	<bufsizeget.h>		/* LIBUC */
#include	<bufsizevar.hh>		/* LIBUC */
#include	<getx.h>		/* LIBUC |getnodedomain(3uc)| */
#include	<vecstr.h>		/* LIBUC */
#include	<expcook.h>		/* LIBUC */
#include	<snx.h>			/* LIBUC */
#include	<sfx.h>			/* LIBUC */
#include	<rmx.h>			/* LIBUC */
#include	<mkpathx.h>		/* LIBUC */
#include	<permx.h>		/* LIBUC */
#include	<isnot.h>		/* LIBUC */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */
#include	<libdebug.h>		/* LIBDEBUG |DEBUGPRINTF(3debug)| */
#include	<proginfo.hh>

#pragma		GCC dependency		"mod/libutil.ccm"
#pragma		GCC dependency		"mod/uconstants.ccm"

module proginfo.help ;

import libutil ;			/* |lenstr(3u)| */
import uconstants ;			/* |sysword(3u)| */
import ucstream ;
import proginfo.base ;

/* local defines */

#ifndef	KBUFLEN
#define	KBUFLEN		40
#endif

#define	EXPANDMULT	2		/* multiply factor cookie expands */

#ifndef	HELPSCHEDFNAME
#define	HELPSCHEDFNAME	"etc/printhelp.filesched"
#endif

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif


/* imported namespaces */

using libuc::mem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct vars {
	int		maxnodelen ;
	int		maxhostlen ;
	int		maxcombolen ;
	operator int	() noex ;
    } ; /* end struct */
} /* end namespace */

namespace {
    struct helper ;
    typedef int (helper::*helper_m)() noex ;
    struct helper {
	PI		*pip ;
	cchar		*pr ;
	cchar		*sn ;
	cchar		*fn ;
	char		*tbuf ;
	vecstr		svars ;
	int		tlen ;
	helper(PI *i,cc *p,cc *s,cc *f) noex : pip(i), pr(p), sn(s) { 
	    fn = f ;
	} ; /* end ctor */
 	int start	(char *,int) noex ;
	int finish	() noex ;
	operator int	() noex ;
	int sched	(mainv) noex ;
	int schedfile	() noex ;
	int schedlocal	() noex ;
    } ; /* end struct (helper) */
} /* end namespace */

namespace {
    struct cooker : expcook {
	ccp pr ;
	ccp sn ;
	cooker(ccp p,ccp s) noex : pr(p), sn(s) { } ;
	operator int	() noex ;
	int loads	() noex ;
	int load1	(ccp,ccp,charp,int) noex ;
	int load2	(ccp,ccp,charp,int) noex ;
    } ; /* end struct (cooker) */
    typedef int (cooker::*cooker_m)(ccp,ccp,charp,int) noex ;
} /* end namespace */


/* forward references */

local int	printfile	(PI *,cc *,cc *,cc *) noex ;
local int	printproc	(PI *,cc *,cc *,cc *) noex ;
local int	printout	(PI *,expcook *,cc *) noex ;

local int	vecstr_loadscheds(vecstr *,cchar *,cchar *) noex ;


/* local variables */

constexpr cpcchar	schedule[] = {
	"%r/%l/%n/%n.%f",
	"%r/%l/%n/%f",
	"%r/share/%h/%n.%f",
	"%r/share/%h/%n",
	"/usr/extra/share/%h/%n.%f",
	"/usr/extra/share/%h/%n",
	"%r/%l/%h/%n.%f",
	"%r/%l/%h/%n",
	"%r/%l/%n.%f",
	"%r/%n.%f",
	"%n.%f",
	nullptr
} ; /* end array */

enum expkeys {
	expkey_sn,
	expkey_ss,
	expkey_pr,
	expkey_rn,
	expkey_overlast
} ; /* end enum */

constexpr cpcchar	expkeys[] = {
	"SN",
	"SS",
	"PR",
	"RN",
	nullptr
} ; /* end array */

static vars		var ;
static bufsizevar	maxpathlen	(bufsize_mp) ;
cbool			f_debug		= CF_DEBUG ;

constexpr helper_m	helpsubs[] = {
	&helper::schedfile,
	&helper::schedlocal
} ; /* end initialization */

constexpr cooker_m	cooksubs[] = {
	&cooker::load1,
	&cooker::load2
} ; /* end initialization */


/* exported variables */


/* exported subroutines */

int piprinthelp(PI *pip,cchar *sn,cchar *fn) noex {
	int		rs = SR_FAULT ;
	int		len = 0 ; /* return-value */
	DEBUGPRINTF("ent\n") ;
	if ((fn == nullptr) || (fn[0] == eos)) {
	    fn = sysword.w_help ;
	} /* end */
	DEBUGPRINTF("fn=%s\n",fn) ;
	if (pip && sn) ylikely {
	    rs = SR_INVALID ;
	    if (sn[0]) ylikely {
		if (static cint rsv = var ; (rs = rsv) >= 0) {
		    if (ccharp pr = pip->rootdname) {
		        DEBUGPRINTF("pr=%s\n",pr) ;
	                if (fn[0] != '/') {
			    DEBUGPRINTF("help rel\n") ;
		            rs = printfile(pip,pr,sn,fn) ;
		            len = rs ;
		        } else {
			    DEBUGPRINTF("help abs\n") ;
		            rs = printproc(pip,pr,sn,fn) ;
		            len = rs ;
		        } /* end */
		    } /* end if (program-root) */
		    DEBUGPRINTF("out rs=%d\n",rs) ;
		} /* end if (mkvars) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	DEBUGPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (piprinthelp) */


/* local subroutines */

local int printfile(PI *pip,cc *pr,cc *sn,cc *fn) noex {
    	cnullptr	np{} ;
	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	if (char *tbuf ; (rs = mem.mp(&tbuf)) >= 0) {
	    cint	tlen = rs ;
	    if (strochr(fn,'/') != np) {
	        if ((rs = mkpath(tbuf,pr,fn)) >= 0) {
	            if ((rs = uc_access(tbuf,R_OK)) >= 0) {
		        rs = printproc(pip,pr,sn,tbuf) ;
			len = rs ;
		    } /* end */
	        } /* end if */
	    } else {
		charp rb = tbuf ;
		int   rl = tlen ;
		if (helper ho(pip,pr,sn,fn) ; (rs = ho.start(rb,rl)) >= 0) {
		    {
			rs = ho ;
			len = rs ;
		    }
		    rs1 = ho.finish() ;
		    if (rs >= 0) rs = rs1 ;
		} /* end if (helper) */
	    } /* end if (searching for file) */
	    rs1 = mem.free(tbuf) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (printfile) */

local int printproc(PI *pip,cc *pr,cc *sn,cc *fn) noex {
	int		rs ;
	int		rs1 ;
	int		wlen = 0 ; /* return-value */
	DEBUGPRINTF("ent\n") ;
	if (cooker ck(pr,sn) ; (rs = ck.start) >= 0) {
	DEBUGPRINTF("mid1 rs=%d\n",rs) ;
	    if ((rs = ck) >= 0) {
	DEBUGPRINTF("mid2 rs=%d\n",rs) ;
	        rs = printout(pip,&ck,fn) ;
	        wlen += rs ;
	DEBUGPRINTF("mid3 rs=%d\n",rs) ;
	    } /* end if (expcook_load) */
	DEBUGPRINTF("mid4 rs=%d\n",rs) ;
	    rs1 = ck.finish ;
	    if (rs >= 0) rs = rs1 ;
	DEBUGPRINTF("mid5 rs=%d\n",rs) ;
	} /* end if (expcook) */
	DEBUGPRINTF("ret rs=%d wlen=%d\n",rs,wlen) ;
	return (rs >= 0) ? wlen : rs ;
} /* end subroutine (printproc) */

local int printout(PI *pip,expcook *ecp,cc *fn) noex {
	int		rs ;
	int		rs1 ;
	int		wlen = 0 ;
	DEBUGPRINTF("ent\n") ;
	if (char *lbuf ; (rs = mem.ml(&lbuf)) >= 0) {
	    cint	llen = rs ;
	    cint	elen = (EXPANDMULT * rs) ;
	DEBUGPRINTF("mid1 rs=%d\n",rs) ;
	    if (char *ebuf ; (rs = mem.mall((elen+1),&ebuf)) >= 0) {
	DEBUGPRINTF("mid2 rs=%d\n",rs) ;
	        if (ucstream hf ; (rs = hf.open(fn,"r",0666)) >= 0) {
	DEBUGPRINTF("mid3 rs=%d\n",rs) ;
	            while ((rs = hf.readln(lbuf,llen)) > 0) {
	                cint len = rmeol(lbuf,rs) ;
	DEBUGPRINTF("mid4 rs=%d\n",rs) ;
		        if ((rs = ecp->exp(0,ebuf,elen,lbuf,len)) >= 0) {
	DEBUGPRINTF("mid5 rs=%d\n",rs) ;
			    rs = pip->eprint(ebuf,rs) ;
	                    wlen += rs ;
	DEBUGPRINTF("mid6 rs=%d\n",rs) ;
		        } /* end if (expansion) */
	                if (rs < 0) break ;
	            } /* end while */
	DEBUGPRINTF("mid7 rs=%d\n",rs) ;
	            rs1 = hf.close ;
		    if (rs >= 0) rs = rs1 ;
	DEBUGPRINTF("mid8 rs=%d\n",rs) ;
	        } /* end if (opened helpfile) */
	DEBUGPRINTF("mid9 rs=%d\n",rs) ;
		rs1 = mem.free(ebuf) ;
		if (rs >= 0) rs = rs1 ;
	DEBUGPRINTF("mid10 rs=%d\n",rs) ;
	    } /* end if (m-a-f) */
	DEBUGPRINTF("mid11 rs=%d\n",rs) ;
	    rs1 = mem.free(lbuf) ;
	    if (rs >= 0) rs = rs1 ;
	DEBUGPRINTF("mid12 rs=%d\n",rs) ;
	} /* end if (m-a-f) */
	DEBUGPRINTF("ret rs=%d wlen=%d\n",rs,wlen) ;
	return (rs >= 0) ? wlen : rs ;
} /* end subroutine (printout) */

int helper::start(char *b,int l) noex {
	vecstr		*svp = &svars ;
	cint		vn = 6 ;
	cint		vo = 0 ;
	int		rs ;
	tbuf = b ;
	tlen = l ;
	if ((rs = vecstr_start(svp,vn,vo)) >= 0) {
	    rs = vecstr_loadscheds(svp,pr,sn) ;
	} /* end */
	return rs ;
} /* end method (helper::start) */

int helper::finish() noex {
	vecstr		*svp = &svars ;
	int		rs = SR_OK ;
	int		rs1 ;
	{
	    rs1 = vecstr_finish(svp) ;
	    if (rs >= 0) rs = rs1 ;
	}
	return rs ;
} /* end method (helper::finish) */

helper::operator int () noex {
	int		rs = SR_OK ;
	DEBUGPRINTF("ent\n") ;
	for (cauto &m : helpsubs) {
	    rs = (this->*m)() ;
	DEBUGPRINTF("sub() rs=%d\n",rs) ;
	    if (rs < 0) break ;
	} /* end for */
	DEBUGPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (helper::operator) */

int helper::schedfile() noex {
    	cnullptr	np{} ;
	int		rs ;
	int		rs1 ;
	int		len = 0 ; /* return-value */
	if ((rs = mkpath2(tbuf,pr,HELPSCHEDFNAME)) >= 0) ylikely {
	    if ((rs = perm(tbuf,-1,-1,np,R_OK)) >= 0) {
		cint	vn = 15 ;
		cint	vo = vecstrm.compact ;
		vecstr	hs ;
	        if ((rs = vecstr_start(&hs,vn,vo)) >= 0) {
	            if ((rs = vecstr_loadfile(&hs,false,tbuf)) >= 0) {
			mainv	spp{} ;
	                if ((rs = vecstr_getvec(&hs,&spp)) >= 0) {
			    rs = sched(spp) ;
			    len = rs ;
			}
		    } else if (isNotPresent(rs)) {
			rs = SR_OK ;
		    } /* end */
	    	    rs1 = vecstr_finish(&hs) ;
		    if (rs >= 0) rs = rs1 ;
	        } /* end if (vecstr) */
	    } else if (isNotPresent(rs)) {
	        rs = SR_OK ;
	    } /* end */
	} /* end if (mkpath) */
	return (rs >= 0) ? len : rs ;
} /* end method (helper::schedfile) */

int helper::schedlocal() noex {
	return sched(schedule) ;
} /* end method (helper::schedlocal) */

int helper::sched(mainv spp) noex {
	vecstr		*svp = &svars ;
	int		rs ;
	int		len = 0 ; /* return-value */
	DEBUGPRINTF("ent\n") ;
	if ((rs = permsched(spp,svp,tbuf,tlen,fn,R_OK)) >= 0) {
	    DEBUGPRINTF("permsched() ok rs=%d\n",rs) ;
	    rs = printproc(pip,pr,sn,tbuf) ;
	    len = rs ;
	    DEBUGPRINTF("printproc() rs=%d\n",rs) ;
	} else if (isNotAccess(rs)) {
	    DEBUGPRINTF("permsched() er rs=%d\n",rs) ;
	    rs = SR_OK ;
	} /* end */
	DEBUGPRINTF("ret rs=%d\n",rs) ;
	return (rs >= 0) ? len : rs ;
} /* end method (helper::sched) */

local int vecstr_loadscheds(vecstr *slp,cchar *pr,cchar *sn) noex {
	int		rs = SR_OK ;
	cchar		keys[] = "rlhn" ;
	char		kbuf[2] = {} ;
	for (int k, i = 0 ; ((k = keys[i])) ; i += 1) {
	    ccharp vap = nullptr ;
	    switch (k) {
	    case 'r':
		vap = pr ;
		break ;
	    case 'l':
		vap = sysword.w_lib ;
		break ;
	    case 'h':
		vap = sysword.w_help ;
		break ;
	    case 'n':
		vap = (sn) ? sn : "prog" ;
		break ;
	    } /* end switch */
	    if ((rs >= 0) && vap) {
		kbuf[0] = char(k) ;
	        rs = slp->envadd(kbuf,vap) ;
	    } /* end if */
	    if (rs < 0) break ;
	} /* end for */
	return rs ;
} /* end subroutine (vecstr_loadscheds) */

cooker::operator int () noex {
	cint		sz = var.maxcombolen ;
	int		rs ;
	int		rs1 ;
	DEBUGPRINTF("ent\n") ;
	if (char *nn ; (rs = mem.mall(sz,&nn)) >= 0) ylikely {
	    char *dn = (nn + (var.maxnodelen + 1)) ;
	    if ((rs = getnodedomain(nn,dn)) >= 0) ylikely {
	        if (char *hbuf ; (rs = mem.hostname(&hbuf)) >= 0) ylikely {
		    cint hlen = rs ;
	DEBUGPRINTF("-> for-bef rs=%d\n",rs) ;
		    for (cauto &m : cooksubs) {
			rs = (this->*m)(nn,dn,hbuf,hlen) ;
	DEBUGPRINTF("-> for-sub rs=%d\n",rs) ;
			if (rs < 0) break ;
		    } /* end for */
	DEBUGPRINTF("-> for-aft rs=%d\n",rs) ;
		    rs1 = mem.free(hbuf) ;
		    if (rs >= 0) rs = rs1 ;
	        } /* end if (m-a-f) */
	    } /* end if (getnodedomain) */
	    rs1 = mem.free(nn) ;
	    if (rs >= 0) rs = rs1 ;
	} /* end if (m-a-f) */
	DEBUGPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (cooker::operator) */

int cooker::load1(ccp nn,ccp dn,char *hbuf,int hlen) noex {
    	int		rs = SR_OK ;
        cchar       *ks = "SNDHPR" ;
        char        kbuf[KBUFLEN+1] = {} ;
	DEBUGPRINTF("ent\n") ;
        for (int i = 0 ; (rs >= 0) && ks[i] ; i += 1) {
            cint    kch = mkchar(ks[i]) ;
            int     val = -1 ;
            ccharp  vap = nullptr ;
	    DEBUGPRINTF("k=%c\n",kch) ;
            switch (kch) {
            case 'S':
                vap = sn ;
                break ;
            case 'N':
                vap = nn ;
                break ;
            case 'D':
                vap = dn ;
                break ;
            case 'H':
                if ((rs = snsds(hbuf,hlen,nn,dn)) >= 0) {
                    val = rs ;
                    vap = hbuf ;
                }
                break ;
            case 'P':
                vap = pr ;
                break ;
            case 'R':
                val = sfbasename(pr,-1,&vap) ;
                break ;
            } /* end switch */
	    DEBUGPRINTF("switch-aft rs=%d\n",rs) ;
            if ((rs >= 0) && vap) {
                kbuf[0] = char(kch) ;
		{
		    strnul va(vap,val) ;
	            DEBUGPRINTF("va=%s\n",ccp(va)) ;
		}
                rs = add(kbuf,vap,val) ;
	        DEBUGPRINTF("add() rs=%d\n",rs) ;
            } /* end if (ok) */
        } /* end for */
	DEBUGPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end method (cooker::load1) */
	            
int cooker::load2(ccp nn,ccp dn,char *hbuf,int hlen) noex {
	cint		n = expkey_overlast ;
    	int		rs = SR_OK ;
	(void) nn ;
	(void) dn ;
	(void) hlen ;
        for (int i = 0 ; (rs >= 0) && (i < n) ; i += 1) {
            int         val = -1 ;
            ccharp      vap = nullptr ;
            switch (i) {
            case expkey_sn:
                vap = sn ;
                break ;
            case expkey_ss:
		rs = sncpyuc(hbuf,hlen,sn) ;
                vap = hbuf ;
                val = rs ;
                break ;
            case expkey_pr:
                vap = pr ;
                break ;
            case expkey_rn:
                val = sfbasename(pr,-1,&vap) ;
                break ;
            } /* end switch */
            if ((rs >= 0) && vap) {
                rs = add(expkeys[i],vap,val) ;
            } /* end if (ok) */
        } /* end for */
	return rs ;
} /* end method (cooker::load2) */

vars::operator int () noex {
	int		rs ;
	if ((rs = bufsizeget(bufsize_hostname)) >= 0) {
	    var.maxhostlen = rs ;
	    if ((rs = bufsizeget(bufsize_nn)) >= 0) {
	        var.maxnodelen = rs ;
		var.maxcombolen = ((var.maxhostlen + 1) + rs) ;
	    }
	} /* end */
	return rs ;
} /* end method (vars::operator) */


