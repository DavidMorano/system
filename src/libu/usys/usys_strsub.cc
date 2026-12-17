/* usys_strsub SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* miscellaneous (STRSUB) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This subroutine was written to get some commonality across
	our most used operating systems. 

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Names:
	strsub
	strsubn

	Description:
	This file contains the UNIX® system types that the brain-damaged
	MacOS operating system does NOT have.  We are trying in a very
	small way to make up for some of the immense brain-damage within

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |strstr(3c)| + |strnstr(3c) */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_strnstr.h"	/* in case system does not have */
#include	"usys_strsub.h"


    extern char *strsub		(cchar *sp,cchar *ss)		noex {
	charp rp = nullptr ;
    	if (sp && ss) ylikely {
	    rp = strstr(sp,ss) ;
	} /* end if (non-null) */
    	return rp ;
    } /* end subroutine */

    extern char *strsubn	(cchar *sp,cchar *ss,int n)	noex {
	charp rp = nullptr ;
    	if (sp && ss && (n > 0)) ylikely {
    	    csize nsize = size_t(n) ;
	    rp = strnstr(sp,ss,nsize) ;
	} /* end if (non-null) */
    	return rp ;
    } /* end subroutine */


