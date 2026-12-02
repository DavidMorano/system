/* strnwcpyxc HEADER (fixed-size destiantion buffer) */
/* charset=ISO8859-1 */
/* lang=C20 */

/* copy a counted c-string to a fixed-size destination buffer w/ case-convert */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRNWCPYXC_INCLUDE
#define	STRNWCPYXC_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern char	* strnwcpybc (char *,int,cchar *,int) noex ;
    extern char	* strnwcpylc (char *,int,cchar *,int) noex ;
    extern char	* strnwcpyuc (char *,int,cchar *,int) noex ;
    extern char	* strnwcpyfc (char *,int,cchar *,int) noex ;
EXTERNC_end

#ifdef	__cplusplus
    inline char	* strnwcpybc (char *dp,int dl,cchar *sp) noex {
    	return strnwcpybc(dp,dl,sp,-1) ;
    } /* end */
    inline char	* strnwcpylc (char *dp,int dl,cchar *sp) noex {
    	return strnwcpylc(dp,dl,sp,-1) ;
    } /* end */
    inline char	* strnwcpyuc (char *dp,int dl,cchar *sp) noex {
    	return strnwcpyuc(dp,dl,sp,-1) ;
    } /* end */
    inline char	* strnwcpyfc (char *dp,int dl,cchar *sp) noex {
    	return strnwcpyfc(dp,dl,sp,-1) ;
    } /* end */
#endif /* __cplusplus */


#endif /* STRNWCPYXC_INCLUDE */


