/* usys_stpcpyn SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* concatenate strings */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	stpcpyn

	Description:
	Copy a number of byyes of a string (from a srouce) to a
	destination buffer.
	
	Synopsis:
	char *stpcpyn(char *dbuf,cchar *sp,int n) noex

	Arguments:
	dbuf		destination buffer pointer
	sp		source c-string pointer
	n		number of bytes to copy

	Returns:
	-		pointer to the last byte in the destination buffer

	Notes:
	I hate these stupid interfaces that feature the 'size_t' type.
	That type is:
	a) bigger than necessary (how many c-strings are over 4G-Bytes?)
	b) is unsigned, so given a special value (as negative) is not
	possible.
	Gag!

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* CSTD */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstring>		/* CSTD |stpncpy(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"usys_stpcpyn.h"


/* local defines */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

char *stpcpyn(char *dp,cc *sp,int n) noex {
    	csize nsz = size_t(n) ;
	return stpncpy(dp,sp,nsz) ;
} /* end subroutine (stpcpyn1) */


