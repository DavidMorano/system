/* usys_strx HEADER */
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

  	Names:
	strbrk
	strcpyn
	strcpyw
	strsetn
	strsetw
	strcpyw

  	Description:
	These are a part of a group of subroutines that should have 
	always been available in all POSIX-like systems.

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
    extern charp strstrn(ccharp,ccharp,int)	noex ;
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


