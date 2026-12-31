/* openshm HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* open a shared-memory segment */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-10, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	OPENSHM_INCLUDE
#define	OPENSHM_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int openshmtmpx	(mode_t) noex ;
    extern int openshmtmp	(char *,int,mode_t) noex ;
EXTERNC_end


#endif /* OPENSHM_INCLUDE */


