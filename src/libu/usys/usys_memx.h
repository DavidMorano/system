/* usys_memx HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscelllaneous (XXX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	usys_memx

  	Description:
	These are a part of a group of subroutines that hould have 
	always been available in all POSIX-like systems.

*******************************************************************************/

#ifndef	USYSMEMX_INCLUDE
#define	USYSMEMX_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern void	*memochr(void *,int,size_t)	noex ;
    extern void	*memrchr(void *,int,size_t)	noex ;
EXTERNC_end


#endif /* USYSMEMX_INCLUDE */


