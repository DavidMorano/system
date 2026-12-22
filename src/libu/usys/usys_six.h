/* usys_six HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscellaneous (XXX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	usys_six

  	Description:
	These are a part of a group of subroutines that hould have 
	always been available in all POSIX-like systems.

*******************************************************************************/

#ifndef	USYSSIX_INCLUDE
#define	USYSSIX_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern int siochr_pos(cchar *,int,int) noex ;
EXTERNC_end

EXTERNC_beg
    extern int siosub	(ccharp,int,ccharp) noex ;
    extern int sirsub	(ccharp,int,ccharp) noex ;
EXTERNC_end

EXTERNC_beg
    extern int sisub	(ccharp,int,ccharp) noex ;
EXTERNC_end

#ifdef	__cplusplus
    inline int siosub	(ccharp ts,ccharp ss) noex {
	return siosub(ts,-1,ss) ;
    } /* end */
    inline int sirsub	(ccharp ts,ccharp ss) noex {
	return sirsub(ts,-1,ss) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int sisub	(ccharp ts,ccharp ss) noex {
	return sisub(ts,-1,ss) ;
    } /* end */
#endif /* __cplusplus */


#endif /* USYSSIX_INCLUDE */


