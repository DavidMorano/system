/* cfroman HEADER */
/* charset=ISO8859-1 */
/* lang=C++11 */

/* convert from Roman Numeral to binary integer */
/* version %I% last-modified %G% */


/* revision history:

	= 2017-08-15, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 2017 David A­D­ Morano.  All rights reserved. */

#ifndef	CFROMAN_INCLUDE
#define	CFROMAN_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<stdintx.h>		/* LIBU */


EXTERNC_beg
    extern int cfromansi	(cchar *,int,sint *)		noex ;
    extern int cfromansl	(cchar *,int,slong *)		noex ;
    extern int cfromansll	(cchar *,int,slonglong *)	noex ;
EXTERNC_end

EXTERNC_beg
    extern int cfromanui	(cchar *,int,uint *)		noex ;
    extern int cfromanul	(cchar *,int,ulong *)		noex ;
    extern int cfromanull	(cchar *,int,ulonglong *)	noex ;
EXTERNC_end

#ifdef	__cplusplus
    inline int cfroman(cchar *sp,int sl,sint *rp)		noex {
	return cfromansi(sp,sl,rp) ;
    } /* end */
    inline int cfroman(cchar *sp,int sl,slong *rp)		noex {
	return cfromansl(sp,sl,rp) ;
    } /* end */
    inline int cfroman(cchar *sp,int sl,slonglong *rp)		noex {
	return cfromansll(sp,sl,rp) ;
    } /* end */
#endif /* __cplusplus */

#if	__cplusplus
    inline int cfroman(cchar *sp,int sl,uint *rp)		noex {
	return cfromanui(sp,sl,rp) ;
    } /* end */
    inline int cfroman(cchar *sp,int sl,ulong *rp)		noex {
	return cfromanul(sp,sl,rp) ;
    } /* end */
    inline int cfroman(cchar *sp,int sl,ulonglong *rp)		noex {
	return cfromanull(sp,sl,rp) ; /* end */
    } /* end */
#endif /* __cplusplus */


#endif /* CFROMAN_INCLUDE */


