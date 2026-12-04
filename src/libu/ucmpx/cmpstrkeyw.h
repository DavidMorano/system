/* cmpstrkeyw HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* c-string comparisons w/ maximum length and case variations */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-09-10, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	CMPSTRKEYW_INCLUDE
#define	CMPSTRKEYW_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern int	cmpstrkeywbc		(cchar *,cchar *,int) noex ;
    extern int	cmpstrkeywic		(cchar *,cchar *,int) noex ;
    extern int	cmpstrkeywfc		(cchar *,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int cmpstrkeyw		(cchar *a,cchar *sp,int sl) noex {
    	return cmpstrkeywbc(a,sp,sl) ;
    } /* end */
EXTERNC_end

EXTERNC_beg
    extern int	cmpstrkeywbco		(cchar *,cchar *,int) noex ;
    extern int	cmpstrkeywbcr		(cchar *,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    extern int	cmpstrkeywico		(cchar *,cchar *,int) noex ;
    extern int	cmpstrkeywicr		(cchar *,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    extern int	cmpstrkeywfco		(cchar *,cchar *,int) noex ;
    extern int	cmpstrkeywfcr		(cchar *,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    extern int	cmpstrkeywøbco	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkeywøbcr	(cchar *,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    extern int	cmpstrkeywøico	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkeywøicr	(cchar *,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    extern int	cmpstrkeywøfco	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkeywøfcr	(cchar *,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int cmpstrkeywøbc	(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrkeywøbco(s1,s2,n) ;
    } /* end */
    local inline int cmpstrkeywøic	(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrkeywøico(s1,s2,n) ;
    } /* end */
    local inline int cmpstrkeywøfc	(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrkeywøfco(s1,s2,n) ;
    } /* end */
EXTERNC_end

#ifdef	__cplusplus
    inline int	cmpstrkeyw	(cchar *s1,cchar *s2) noex {
    	return cmpstrkeyw(s1,s2,-1) ;
    } /* end */
#endif /* __cplusplus */


#endif /* CMPSTRKEYW_INCLUDE */


