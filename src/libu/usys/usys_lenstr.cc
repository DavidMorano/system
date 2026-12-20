/* usys_lenstr SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* UNIX® system emulated support */
/* version %I% last-modified %G% */


/* revision history:

	= 2001-04-11, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 2001 David A-D- Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	lenstr

	Description:
	Return the length of a c-string.

	Important note:
	On Darwin (MacOS) the header 'sys/random.h' -- which is
	supposed to contain the declaration for the subroutine
	|getentropy(2)| --  is broken when using GCC (G++) as the
	compiler.  It figures.  So I declared the |getentropy(2)|
	subroutine myself below.  This cr*p gets very old after a
	while.

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |str{n}len(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usysrets.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_lenstr.hh"


namespace usys {
    int lenstr(cchar *sp,int sl) noex {
	int rl = -1 ;
	if (sp) ylikely {
	    size_t rsz = 0 ;
	    if (sl > 0) {
		csize ssz = size_t(sl) ;
	        rsz = strnlen(sp,ssz) ;
	    } else if (sl < 0) {
	        rsz = strlen(sp) ;
	    } /* end */
	    rl = saturate<int>(rsz) ;
	} /* end if */
	return rl ;
    } /* end subroutine (lenstr) */
} /* end namespace (usys) */


