/* dircount SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* return the count of (non-overhead) files in the given directory */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services (RNS).

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	dircount

	Description:
	We return the count of non-overhead entries in the given
	directory.

	Synopsis:
	int dircount(cchar *dname) noex

	Arguments:
	dname		directory name (as a string)

	Returns:
	>=		count of files
	<0		error (system-return)

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<fsdir.h>		/* LIBUC */
#include	<hasx.h>		/* LIBUC */
#include	<localmisc.h>		/* LIBU */

#include	"dircount.h"


/* local defines */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local int dircounter(cchar *) noex ;


/* local variables */


/* exported variables */


/* exported subroutines */

int dircount(cchar *dname) noex {
	int		rs = SR_FAULT ;
	int		c = 0 ;
	if (dname) ylikely {
	    rs = SR_FAULT ;
	    if (dname[0]) ylikely {
		rs = dircounter(dname) ;
		c = rs ;
	    } /* end if (valid) */
	} /* end if (magic) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (dircount) */


/* local subroutines */

local int dircounter(cchar *dname) noex {
    	int		rs ;
	int		rs1 ;
	int		c = 0 ;
        if (char *nbuf ; (rs = lm_mn(&nbuf)) >= 0) ylikely {
            cint        nlen = rs ;
            if (fsdir d ; (rs = d.open(dname)) >= 0) ylikely {
		for (fsdir_ent de ; (rs = d.read(&de,nbuf,nlen)) > 0 ; ) {
                    if (hasNotDots(nbuf,rs)) {
                        c += 1 ;
                    } /* end (not dots) */
                } /* end for */
                rs1 = d.close ;
                if (rs >= 0) rs = rs1 ;
            } /* end if (fsdir) */
            rs1 = lm_free(nbuf) ;
            if (rs >= 0) rs = rs1 ;
        } /* end if (m-a-f) */
	return (rs >= 0) ? c : rs ;
} /* end subroutine (dircounter) */


