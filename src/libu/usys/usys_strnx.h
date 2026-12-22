/* usys_strnx HEADER */
/* charset=ISO8859-1 */
/* lang=C20 (conformance reviewed) */

/* C-language library-extension subroutines */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-23, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright (c) 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	strnochr_pos

	Description:
	Try to find a character (or a substring) in the given counted
	c-string and return a pointer to that found character, if
	it is indeed found.

*******************************************************************************/

#ifndef USYSSTRNX_INCLUDE
#define	USYSSTRNX_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern charp	strnochr_pos(cchar *,int,int) noex ;
EXTERNC_end

EXTERNC_beg
    extern charp	strnosub(ccharp,int,ccharp) noex ;
    extern charp	strnrsub(ccharp,int,ccharp) noex ;
EXTERNC_end

EXTERNC_beg
    extern charp	strnsub(ccharp,int,ccharp) noex ;
EXTERNC_end


#endif	/* USYSSTRNX_INCLUDE */


