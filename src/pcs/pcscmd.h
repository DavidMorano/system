/* pcs-cmd HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* PCS Commands */
/* version %I% last-modified %G% */


/* revision history:

	= 2004-05-14, David A­D­ Morano
	Originally written for Rightcore Network Services.

*/

/* Copyright © 2000 David A­D­ Morano.  All rights reserved. */

#ifndef	PCSCMD_INCLUDE
#define	PCSCMD_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
extern int	pcscmd(PROGINFO *,cchar *) noex ;
extern int	pcscmd_svcname(PROGINFO *,int,cchar **) noex ;
EXTERNC_end


#endif /* PCSCMD_INCLUDE */


