/* itimerval HEADER (Internval-Timer-Value) */
/* charset=ISO8859-1 */
/* lang=C99 */

/* interval-timer object methods */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Object:
	itimerval

	Description:
	Methods for the ITIMERVAL object.

*******************************************************************************/

#ifndef	ITIMERVAL_INCLUDE
#define	ITIMERVAL_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* CSTD */
#include	<usysbase.h>		/* CSTD */
#include	<timeval.hh>		/* CSTD */


EXTERNC_beg
    extern int itimerval_load(mut ITIMERVAL *,CTIMEVAL *,CTIMEVAL *) noex ;
EXTERNC_end

#ifdef	__cplusplus
    extern const itimerval operator - (con itimerval &,con itimerval &) noex ;
    extern const itimerval operator - (con itimerval &,con time_t) noex ;
    extern bool operator == (con itimerval &,con itimerval &) noex ;
    extern ordcmp_weak operator <=> (con itimerval &,con itimerval &) noex ;
    extern bool operator == (con itimerval &,int) noex ;
    extern ordcmp_weak operator <=> (con itimerval &,int) noex ;
    extern bool operator == (con itimerval &,time_t) noex ;
    extern ordcmp_weak operator <=> (con itimerval &,time_t) noex ;
#endif /* __cplusplus */


#endif /* ITIMERVAL_INCLUDE */


