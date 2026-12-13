/* usys_strx HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscelllaneous (XXX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

	= 2017-08-01, David A­D­ Morano
	Updated for lack of interfaces in MacOS Darwin

*/

/* Copyright © 1998,2017 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	usys_strx

  	Description:
	This file contains the UNIX® system types that the brain-damaged
	MacOS operating system does NOT have.  We are trying in a very
	small way to make up for some of the immense brain-damage within
	the Apple Darwin operating system.

*******************************************************************************/

#ifndef	USYSSTRX_INCLUDE
#define	USYSSTRX_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern charp strbrk	(cchar *,cchar *)	noex ;
EXTERNC_end

EXTERNC_beg
    extern charp strcpyn(charp,ccharp,int)	noex ;
    extern charp strcpyw(charp,ccharp,int)	noex ;
EXTERNC_end

EXTERNC_beg
    extern charp strsetn(char *,int,int)	noex ;
    extern charp strsetw(char *,int,int)	noex ;
EXTERNC_end

#ifdef	__cplusplus
    inline charp strcpyw(charp db,ccharp sp)	noex {
	return strcpyw(db,sp,-1) ;
    } /* end */
#endif /* __cplusplus */


#endif /* USYSSTRX_INCLUDE */


