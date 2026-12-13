/* cfdecmf HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* Convert-From-Decimal-Multiply-Factor */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-17, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	CFDECMF_INCLUDE
#define	CFDECMF_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<stdintx.h>		/* LIBU */


EXTERNC_beg
    extern int cfdecmfi		(cchar *,int,int *)			noex ;
    extern int cfdecmfl		(cchar *,int,long *)			noex ;
    extern int cfdecmfll	(cchar *,int,longlong *)		noex ;
EXTERNC_end

EXTERNC_beg
    extern int cfdecmfui	(cchar *,int,uint *)			noex ;
    extern int cfdecmful	(cchar *,int,ulong *)			noex ;
    extern int cfdecmfull	(cchar *,int,ulonglong *)		noex ;
EXTERNC_end

#if	__cplusplus
    inline int cfdecmf(cchar *sp,int sl,int *rp = nullptr)		noex {
	return cfdecmfi(sp,sl,rp) ;
    } /* end */
    inline int cfdecmf(cchar *sp,int sl,long *rp = nullptr)		noex {
	return cfdecmfl(sp,sl,rp) ;
    } /* end */
    inline int cfdecmf(cchar *sp,int sl,longlong *rp = nullptr)		noex {
	return cfdecmfll(sp,sl,rp) ;
    } /* end */
#endif /* __cplusplus */

#if	__cplusplus
    inline int cfdecmf(cchar *sp,int sl,uint *rp = nullptr)		noex {
	return cfdecmfui(sp,sl,rp) ;
    } /* end */
    inline int cfdecmf(cchar *sp,int sl,ulong *rp = nullptr)		noex {
	return cfdecmful(sp,sl,rp) ;
    } /* end */
    inline int cfdecmf(cchar *sp,int sl,ulonglong *rp = nullptr)	noex {
	return cfdecmfull(sp,sl,rp) ;
    } /* end */
#endif /* __cplusplus */


#endif /* CFDECMF_INCLUDE */


