/* strtox HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* convert a c-string of various number bases to an integer type */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-09-03, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRTOX_INCLUDE
#define	STRTOX_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<stdintx.h>		/* LIBU */


EXTERNC_begin
    extern sint		strtoxsi(cchar *,char **,int) noex ;	/* 32-bits */
    extern uint		strtoxui(cchar *,char **,int) noex ;	/* 32-bits */
EXTERNC_end

EXTERNC_begin
    extern slong	strtoxsl(cchar *,char **,int) noex ;	/* 64-bits */
    extern ulong	strtoxul(cchar *,char **,int) noex ;	/* 64-bits */
EXTERNC_end

EXTERNC_begin
    extern slonglong	strtoxsll(cchar *,char **,int) noex ;	/* 128-bits */
    extern ulonglong	strtoxull(cchar *,char **,int) noex ;	/* 128-bits */
EXTERNC_end

EXTERNC_begin
    local inline int		strtoxi	(cchar *sp,char **endpp,int b) noex {
    	return strtoxsi(sp,endpp,b) ;
    } /* end subroutine */
    local inline long		strtoxl	(cchar *sp,char **endpp,int b) noex {
    	return strtoxsl(sp,endpp,b) ;
    } /* end subroutine */
    local inline longlong	strtoxll(cchar *sp,char **endpp,int b) noex {
    	return strtoxsll(sp,endpp,b) ;
    } /* end subroutine */
EXTERNC_end

#ifdef	COMMENT /* this is a 256-bit integer; but it does not yet exist */
#ifdef	__cplusplus
    extern sintmax	strtoxsim(cchar *,char **,int) noex ;	/* 256-bits */
    extern uintmax	strtoxuim(cchar *,char **,int) noex ;	/* 256-bits */
#endif /* __cplusplus */
#endif /* COMMENT */

#ifdef	COMMENT /* this is a 512-bit integer; but it does not yet exist */
#ifdef	__cplusplus
    extern sint512_t	strtos256(cchar *,char **,int) noex ;	/* 512-bits */
    extern uint512_t	strtou256(cchar *,char **,int) noex ;	/* 512-bits */
#endif /* __cplusplus */
#endif /* COMMENT */


#endif /* STRTOX_INCLUDE */


