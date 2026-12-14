/* progloger SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* log handling (general-program) */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* switchable print-outs */

/* revision history:

	= 2008-09-01, David A­D­ Morano
        This subroutine was borrowed and modified from previous generic
        front-end 'main' subroutines.

*/

/* Copyright © 2008 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	progloger

	Description
	Here we do some log-file handling.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/types.h>		/* POSIX */
#include	<sys/param.h>		/* POSIX */
#include	<climits>		/* POSIX */
#include	<unistd.h>		/* POSIX */
#include	<fcntl.h>		/* POSIX */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstdarg>		/* CSTD */
#include	<cstring>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<vecstr.h>		/* LIBUC */
#include	<bfile.h>		/* LIBUC */
#include	<logfile.h>		/* LIBUC */
#include	<fmtstr.h>		/* LIBUC */
#include	<userinfo.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */
#include	<libdebug.h>		/* LIBDEBUG |DEBUGPRINTF(3debug)| */

#include	<proginfo.hh>


/* local defines */

#ifndef	LOGCNAME
#define	LOGCNAME	"log"
#endif

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* switchable print-outs */
#endif


/* external subroutines */

extern "C" {
    extern int	proglogfname(PI *,char *,cchar *,cchar *) noex ;
} /* end extern (C) */


/* external variables */


/* local structures */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

int progloger_begin(PI *pip,cchar *lfn,userinfo *uip) noex {
	int		rs = SR_OK ;
	int		f_opened = false ;

#if	CF_DEBUG
	if (DEBUGLEVEL(3))
	    DEBUGPRINTF("f_log=%u lfn=%s\n",
	        pip->fl.logprog,lfn) ;
#endif

	if (pip->fl.logprog) {
	    cchar	*logcname = LOGCNAME ;
	    char	lbuf[MAXPATHLEN+1] ;
	    if ((rs = proglogfname(pip,lbuf,logcname,lfn)) >= 0) {
	        cchar	**vpp = &pip->lfname ;
	        int	pl = rs ;
#if	CF_DEBUG
	        if (DEBUGLEVEL(3))
	            DEBUGPRINTF("logfname=%s\n",lbuf) ;
#endif
	        if ((rs = proginfo_setentry(pip,vpp,lbuf,pl)) >= 0) {
	            lfn = pip->lfname ;
	            if ((lfn != nullptr) && (lfn[0] != '-')) {
	                LOGFILE		*lhp = &pip->lh ;
	                cchar		*logid = pip->logid ;
	                if ((rs = logfile_open(lhp,lfn,0,0666,logid)) >= 0) {
			    custime	dt = pip->daytime ;
	                    cchar	*pn = pip->progname ;
			    cchar	*sn = pip->searchname ;
			    cchar	*vn = pip->progver ;
	                    f_opened = true ;
	                    pip->pfopen.logprog = true ;
	                    if (pip->debuglevel > 0) {
	                        bprintf(pip->efp,"%s: lf=%s\n",pn,lfn) ;
			    }
	                    if (pip->logsize > 0) {
	                        logfile_cksize(lhp,pip->logsize) ;
			    }
	                    logfile_userinfo(lhp,uip,dt,sn,vn) ;
	                } else if (isNotPresent(rs)) {
	                    rs = SR_OK ;
			} /* end */
	            } /* end if */
	        } /* end if */
	    } /* end if (proglogfname) */
	} /* end if (logprog) */

#if	CF_DEBUG
	if (DEBUGLEVEL(3))
	    DEBUGPRINTF("ret rs=%d f_opened=%u\n",
	        rs,f_opened) ;
#endif

	return (rs >= 0) ? f_opened : rs ;
} /* end subroutine (progloger_begin) */

int progloger_end(PI *pip) noex {
	int		rs = SR_OK ;
	int		rs1 ;

	if (pip->pfopen.logprog) {
	    pip->pfopen.logprog = false ;
	    rs1 = logfile_close(&pip->lh) ;
	    if (rs >= 0) rs = rs1 ;
	}

	return rs ;
} /* end subroutine (progloger_end) */

int progloger_print(PI *pip,cchar *sp,int sl) noex {
	int		rs = SR_OK ;
	if (pip == nullptr) return SR_FAULT ;
	if (sp == nullptr) return SR_FAULT ;
	if (pip->pfopen.logprog) {
	    rs = logfile_print(&pip->lh,sp,sl) ;
	}
	return rs ;
} /* end subroutine (progloger_print) */

/* vprintf-like thing */
int progloger_vprintf(PI *pip,cchar *fmt,va_list ap) noex {
	int		rs = SR_OK ;
	int		wlen = 0 ;

	if (pip == nullptr) return SR_FAULT ;
	if (fmt == nullptr) return SR_FAULT ;

	if (pip->pfopen.logprog) {
	    cint	flen = LINEBUFLEN ;
	    char	fbuf[LINEBUFLEN+1] ;
	    if ((rs = fmtstr(fbuf,flen,0x01,fmt,ap)) >= 0) {
	        rs = progloger_print(pip,fbuf,rs) ;
	        wlen = rs ;
	    }
	}

	return (rs >= 0) ? wlen : rs ;
} /* end subroutine (progloger_vprintf) */

/* PRINTFLIKE2 */
int progloger_printf(PI *pip,cchar *fmt,...) noex {
	int		rs = SR_OK ;
#if	CF_DEBUG
	if (DEBUGLEVEL(5)) {
	DEBUGPRINTF("fmt=>%s<\n",fmt) ;
	DEBUGPRINTF("open=%u\n",pip->pfopen.logprog) ;
	}
#endif
	if (pip->pfopen.logprog) {
	    va_list	ap ;
	    va_begin(ap,fmt) ;
	    rs = progloger_vprintf(pip,fmt,ap) ;
	    va_end(ap) ;
	}
	return rs ;
} /* end subroutine (progloger_printf) */

int progloger_flush(PI *pip) noex {
	int		rs = SR_FAULT ;
	if (pip) {
	    rs = SR_OK ;
	   if (pip->pfopen.logprog) {
	       rs = logfile_flush(&pip->lh) ;
	   }
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (progloger_flush) */


