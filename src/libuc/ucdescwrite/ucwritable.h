/* ucwritable HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* additional UNIX® support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

	= 2017-08-01, David A­D­ Morano
	Updated for lack of interfaces in Apple-Darwin.

*/

/* Copyright © 1998,2017 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Names:
	uc_writable

  	Description:
	Additional (or supplemental) support for UNIX® limits.

	Synopsis:
    	int	uc_writable(int fd,int to) noex

	Arguments:
	fd		file-descriptor
	to		time-out

*******************************************************************************/

#ifndef	UCWRITABLE_INCLUDE
#define	UCWRITABLE_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int	uc_writable(int,int) noex ;
EXTERNC_end


#endif /* UCWRITABLE_INCLUDE */


