/* getzone SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* get current timezone information */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-10, David A­D­ Morano
	This is a spin off of various programs that needed to get
	the machine HZ value.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Names:
	getzonename
	getzoneabbr

	Description:
	Get current time-zone information.

	Synopsis:
	int getzonename(char *rbuf,int rlen) noex
	int getzoneabbr(char *rbuf,int rlen) noex

	Arguments:
	rbuf		result buffer pointer
	rlen		result buffer length

	Returns:
	>=0		number of bytes stored
	<0		error code (system-return)

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"getzone.h"

#pragma		GCC dependency		"mod/uconstants.ccm"

import uconstants ;

/* local defines */


/* imported namespaces */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */

int getzonename(char *rbuf,int rlen) noex {
    	return u_tzname(rbuf,rlen) ;
} /* end subroutine (getzonename) */

int getzoneabbr(char *rbuf,int rlen) noex {
    	return u_tzname(rbuf,rlen) ;
} /* end subroutine (getzoneabbr) */


/* local subroutines */


