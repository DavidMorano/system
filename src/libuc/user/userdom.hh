/* userdom HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find a node in the system HOSTS file and return a domain if found */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-05-06, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

	= 2026-11-28, David A­D­ Morano
	I modularized this.

*/

/* Copyright © 1998,2026 David A­D­ Morano.  All rights reserved. */

#ifndef	USERDOM_INCLUDE
#define	USERDOM_INCLUDE
#ifdef	__cplusplus


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	USERDOM_MAGIC		0x86013495
#define	USERDOM_DEFDOMFN	"/usr/extra/etc/userdomain"


#endif /* __cplusplus */
#endif /* USERDOM_INCLUDE */


