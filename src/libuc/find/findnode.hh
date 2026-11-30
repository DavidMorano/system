/* findnode HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* find a node in the system HOSTS file and return a domain if found */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-05-06, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

	= 2026-11-28, David A­D­ Morano
	I changed this into a module.

*/

/* Copyright © 1998,2026 David A­D­ Morano.  All rights reserved. */

#ifndef	FINDNODE_INCLUDE
#define	FINDNODE_INCLUDE
#ifdef	__cplusplus


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	FINDNODE_MAGIC		0x86543495
#define	FINDNODE_HOSTSFN	"/etc/hosts"


#endif /* __cplusplus */
#endif /* FINDNODE_INCLUDE */


