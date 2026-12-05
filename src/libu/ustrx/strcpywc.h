/* strcpywc HEADER (String-Copy-Write) */
/* charset=ISO8859-1 */
/* lang=C20 */

/* string-copy variant */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRCPYWC_INCLUDE
#define	STRCPYWC_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern char	* strcpywbc (char *,cchar *,int) noex ;
    extern char	* strcpywlc (char *,cchar *,int) noex ;
    extern char	* strcpywuc (char *,cchar *,int) noex ;
    extern char	* strcpywfc (char *,cchar *,int) noex ;
EXTERNC_end

#ifdef	__cplusplus
    inline char	* strcpywbc (char *dp,cchar *sp) noex {
	return strcpywbc(dp,sp,-1) ;
    } /* end */
    inline char	* strcpywlc (char *dp,cchar *sp) noex {
	return strcpywlc(dp,sp,-1) ;
    } /* end */
    inline char	* strcpywuc (char *dp,cchar *sp) noex {
	return strcpywuc(dp,sp,-1) ;
    } /* end */
    inline char	* strcpywfc (char *dp,cchar *sp) noex {
	return strcpywfc(dp,sp,-1) ;
    } /* end */
#endif /* __cplusplus */


#endif /* STRCPYWC_INCLUDE */


