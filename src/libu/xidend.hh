/* xidend HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* some POSIX® constants */
/* version %I% last-modified %G% */


/* revision history:

	= 2001-04-11, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 2001 David A-D- Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	xidend

	Description:
	This file contains some POSIX® constants.

*******************************************************************************/

#ifndef	XIDEND_INCLUDE
#define	XIDEND_INCLUDE
#ifdef	__cplusplus /* (C++ only) */


#include	<envstandards.h>	/* ordered first to configure */
#include	<sys/types.h>		/* POSIX® system types */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


constexpr uid_t		uidend(-1) ;
constexpr gid_t		gidend(-1) ;


#endif /* __cplusplus  (C++ only) */
#endif /* XIDEND_INCLUDE */


