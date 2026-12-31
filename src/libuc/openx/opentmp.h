/* opentmp HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* open a tempoary file (one that is removed immediately) */
/* version %I% last-modified %G% */


/* revision history:

	= 2000-05-14, David A­D­ Morano
	This subroutine was written for Rightcore Network Services
	(RNS).

*/

/* Copyright © 2000 David A­D­ Morano.  All rights reserved. */

#ifndef	OPENTMP_INCLUDE
#define	OPENTMP_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<sys/types.h>		/* POSIX |mode_t| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


enum opentmps {
	opentmp_dgram,
	opentmp_stream,
	opentmp_overlast
} ; /* end enum (opentmpx) */

/* options */
#define	OTM_DGRAM	(1<< opentmp_dgram)	/* open-type-mask DGRAM */
#define	OTM_STREAM	(1<< opentmp_stream)	/* open-type-mask STREAM */


EXTERNC_beg
    extern int opentmpfile	(cchar *,int,mode_t,char *)	noex ;
    extern int opentmpusd	(cchar *,int,mode_t,char *)	noex ;
    extern int opentmpuss	(cchar *,int,mode_t,char *)	noex ;
    extern int opentmp		(cchar *,int,mode_t)		noex ;
EXTERNC_end


#endif /* OPENTMP_INCLUDE */


