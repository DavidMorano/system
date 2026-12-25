/* debugprint HEADER */
/* charset=ISO8859-1 */
/* lang=C20 (conformance reviewed) */

/* debug utilities */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	DEBUGPRINT_INCLUDE
#define	DEBUGPRINT_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<stdarg.h>		/* CSTD |va_list(3c)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define DEBUGOPEN(fn)	({					\
	int rsdebug = 0 ;					\
        if_constexpr (f_debug) {				\
	    rsdebug = debugopen(fn) ;				\
	} ; rsdebug ; \
    }) /* end macro (DEBUGOPEN) */

#ifdef	__cplusplus
#define DEBUGPRINTF(FMT, ...)	({ 				\
	int rsdebug = 0 ;					\
        if_constexpr (f_debug) {				\
            rsdebug = debugprintxf(__func__, FMT __VA_OPT__(,) __VA_ARGS__) ; \
        } ; rsdebug ; \
    }) /* end macro (DEBUGPRINTF) */
#endif /* __cplusplus */

#ifdef	__cplusplus
#define DEBUGPRINTS(str,sbuf,slen) ({					\
	int rsdebug = 0 ;						\
        if_constexpr (f_debug) {					\
            rsdebug = debugprintxs(__func__,(str),(sbuf),(slen)) ;	\
        } ; rsdebug ;							\
    }) /* end macro (DEBUGPRINTS) */
#endif /* __cplusplus */

#define DEBUGCLOSE	debugclose()

EXTERNC_begin
    extern int debugopen	(cchar *) noex ;
    extern int debugclose	(void) noex ;
    [[gnu::format(printf,2,3)]]
    extern int debugprintxf	(cchar *,cchar *,...) noex ; /* special */
    extern int debugprintxs	(ccp,ccp,ccp,int) noex ; /* special */
EXTERNC_end

EXTERNC_begin
    extern int debugwrite	(cchar *,int) noex ;
    extern int debugprint	(cchar *,int) noex ;
    [[gnu::format(printf,1,2)]]
    extern int debugprintf	(cchar *,...) noex ;
    extern int debugvprintf	(cchar *,va_list) noex ;
    extern int debugprintfsz	(cchar *,int) noex ;
EXTERNC_end

EXTERNC_begin
    extern int debugsetfd	(int) noex ;
    extern int debuggetfd	(void) noex ;
EXTERNC_end

EXTERNC_begin
    extern int debugprinthexb	(cchar *,int,cvoid *,int) noex ;
    extern int debugprinthexs	(cchar *,int,cvoid *,int) noex ;
    extern int debugprintdeci	(cchar *,int) noex ;
    extern int debugprinthexi	(cchar *,int) noex ;
    extern int debugprintnum	(cchar *,int) noex ;
EXTERNC_end

#ifdef	__cplusplus
    inline int debugwrite(cchar *sp) noex {
    	return debugwrite(sp,-1) ;
    } /* end */
    inline int debugprint(cchar *sp) noex {
	return debugprint(sp,-1) ;
    } /* end */
    inline int debugprintxs	(ccp fun,ccp str,ccp sp) noex {
	return debugprintxs(fun,str,sp,-1) ;
    } /* end */
#endif /* __cplusplus */


#endif /* DEBUGPRINT_INCLUDE */


