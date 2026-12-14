/* proginfo_base4 MODULE (Module-Implementation) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* program information */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */

/* revision history:

	= 1998-03-17, David A­D­ Morano
	I enhanced this somewhat from my previous version.

	= 2026-10-20, David A­D­ Morano
	Modularized.

*/

/* Copyright © 1998,2026 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Module:
	proginfo_base

	Description:
	This module provides a very basic set of simple subroutines
	for basic program management.

*******************************************************************************/

module ;

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ucmem.h>		/* LIBUC */
#include	<sfx.h>			/* LIBUC */
#include	<localmisc.h>		/* LIBU */
#include	<libdebug.h>		/* LIBDEBUG |DEBUGPRINTF(3debug)| */
#include	<prognamevar.hh>	/* LIBDAM */

#include	"proginfo.hh"

#pragma		GCC dependency		"mod/libutil.ccm"

module proginfo.base ;

import libutil ;			/* |memclear(3u)| */

/* local defines */

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif


/* imported namespaces */

using libuc::mem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local int proginfo_rootproc(PI *) noex ;
local int proginfo_rootname(PI *) noex ;


/* local variables */

statcexpr bool		f_debug		= CF_DEBUG ;


/* exported variables */


/* exported subroutines */

int proginfo_rootdname(PI *pip) noex {
    	cnullptr	np{} ;
	int		rs = SR_FAULT ;
	int		len = 0 ; /* return-value */
	DEBUGPRINTF("ent\n") ;
	if (pip) ylikely {
	    if ((rs = pip->prs) >= 0) ylikely {
	        if (pip->rootdname.vap == np) {
	            if ((rs = proginfo_progdname(pip)) >= 0) {
	                if ((rs = proginfo_rootproc(pip)) > 0) {
			    len = rs ;
	        	    rs = proginfo_rootname(pip) ;
			} /* end if */
	            } /* end subroutine (proginfo_progdname) */
	        } else {
	            len = lenstr(pip->rootdname.vap) ;
	        } /* end */
	    } /* end if (valid) */
	} /* end if (non-null) */
	if_conex (f_debug) {
	    if ((rs >= 0) && (len > 0)) {
	        DEBUGPRINTF("rootdname=%s\n",pip->rootdname.vap) ;
	    }
	} /* end if_conex) */
	if (rs < 0) pip->prs = rs ;
	DEBUGPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (proginfo_rootdname) */


/* local subroutines */

local int proginfo_rootproc(PI *pip) noex {
    	int		rs = SR_OK ;
	int		len = 0 ; /* return-value */
	DEBUGPRINTF("ent\n") ;
	if (ccharp dn = pip->progdname.vap) {
	    ccharp dp ;
	    DEBUGPRINTF("dn=%s\n",dn) ;
	    if (int dl ; (dl = sfdirname(dn,-1,&dp)) > 0) {
	        ccharpp vpp = &pip->rootdname.vap ;
	        len = dl ;
	        rs = pip->setent(vpp,dp,dl) ;
	    } /* end if (sfdirname) */
	} /* end if (non-null) */
	DEBUGPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (proginfo_rootproc) */

local int proginfo_rootname(PI *pip) noex {
    	cnullptr	np{} ;
	int		rs = SR_FAULT ;
	int		len = 0 ; /* return-value */
	if (pip) ylikely {
	    rs = SR_BADFMT ;
	    if ((rs = pip->prs) >= 0) ylikely {
	        if (pip->pr) {
	            if (pip->rootname == np) {
	                ccharp cp ;
	                if (int cl ; (cl = sfbasename(pip->pr,-1,&cp)) > 0) {
		            ccharpp vpp = &pip->rootname ;
		            len = cl ;
		            rs = pip->setent(vpp,cp,cl) ;
	                } /* end */
	            } else {
	                len = lenstr(pip->rootname) ;
	            } /* end */
	        } /* end if (valid) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (proginfo_rootname) */


