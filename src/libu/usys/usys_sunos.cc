/* usys_sunos SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* define various sytem (global) variables */
/* version %I% last-modified %G% */


/* revision history:

	= 2001-04-11, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 2001 David A-D- Morano.  All rights reserved. */

/*******************************************************************************

  	Description:
	I provide some missing system facilities in this module.

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<cerrno>		/* CSTD */
#include	<climits>		/* CSTD |INT_MAX| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysrets.h>		/* LIBU */
#include	<intsat.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys.h"
#include	"usys_sunos.h"


/* USYS_SUNOS start */
#if	defined(OSNAME_SunOS) && (OSNAME_SunOS > 0)
/*----------------------------------------------------------------------------*/

#include	<sys/systeminfo.h>	/* Solaris® */

static sysret_t sunos_sysinfo(char *ubuf,int ulen,int req) noex {
	int		rs = SR_FAULT ;
	int		len = 0 ;
	if (ubuf) {
	    rs = SR_INVALID ;
	    if (req >= 0) {
	        rs = SR_OVERFLOW ;
	        if (ulen >= 1) {
		    csize	usz = (ulen+1) ;
	            if (long res ; (res = sysinfo(req,ubuf,usz)) >= 0) {
			if (res > usz) {
			    rs = SR_OVERFLOW ;
			} else {
			    rs = intsat(res) ;
			    len = rs ;
			} /* end */
		    } else {
		        rs = (neg errno) ;
	            } /* end */
	        } /* end if (not-overflow) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (sunos_sysinfo) */

sysret_t ugetnisdom(char *rbuf,int rlen) noex {
	cint	req = SI_SRPC_DOMAIN ;	/* <- whew! nothing is easy */
	return sunos_sysinfo(rbuf,rlen,req) ;
} /* end subroutine (sunos_ugetnisdom) */


/* LOADAVGINT begin */
#if	defined(SYSHAS_LOADAVGINT) && (SYSHAS_LOADAVGINT > 0)
#ifdef	__cplusplus /* C++ only! */
/*----------------------------------------------------------------------------*/

namespace usys {
    sysret_t kloadavg(int *la,int n) noex {
	int		rs = SR_FAULT ;
	if (la) {
	    if ((rs = __getloadavg(la,n)) < 0) {
		rs = (neg errno) ;
	    } /* end */
	} /* end if (non-null) */
	return rs ;
    } /* end subroutine (kloadavg) */
} /* end namesapce (usys) */

/*----------------------------------------------------------------------------*/
#endif /* __cplusplus (C++ only) */
#endif /* defined(SYSHAS_LOADAVGINT) && (SYSHAS_LOADAVGINT > 0) */
/* LOADAVGINT end */


/*----------------------------------------------------------------------------*/
#endif /* defined(OSNAME_SunOS) && (OSNAME_SunOS > 0) */
/* USYS_SUNOS finish */


