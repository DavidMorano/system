/* haslead HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* does the c-string contain a leading given character (after skipping WS) */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright (c) 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	HASLEAD_INCLUDE
#define	HASLEAD_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern bool	haslead		(cchar *,int,int) noex ;
    extern bool	hasleadcolon	(cchar *,int) noex ;
EXTERNC_end


#endif /* HASLEAD_INCLUDE */


