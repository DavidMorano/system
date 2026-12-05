/* strkeycmp HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* make a character out of an integer */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-09-10, David A­D­ Morano
	This was written for Rightcore Network Services (RNS).
 
*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRKEYCMP_INCLUDE
#define	STRKEYCMP_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */

#include	<strkeydictcmp.h>


EXTERNC_beg
    extern int strkeybasecmpo(cchar *,cchar *) noex ;
    extern int strkeybasecmpr(cchar *,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    extern int strkeycasecmpo(cchar *,cchar *) noex ;
    extern int strkeycasecmpr(cchar *,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    extern int strkeyfoldcmpo(cchar *,cchar *) noex ;
    extern int strkeyfoldcmpr(cchar *,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    extern int strkeybasecmp(cchar *,cchar *) noex ;
    extern int strkeycasecmp(cchar *,cchar *) noex ;
    extern int strkeyfoldcmp(cchar *,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int strkeycmp(cchar *s1,cchar *s2) noex {
    	return strkeybasecmp(s1,s2) ;
    } /* end */
EXTERNC_end

EXTERNC_beg
    extern int strkeyxbasecmpo(cchar *,cchar *) noex ;
    extern int strkeyxbasecmpr(cchar *,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    extern int strkeyxcasecmpo(cchar *,cchar *) noex ;
    extern int strkeyxcasecmpr(cchar *,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    extern int strkeyxfoldcmpo(cchar *,cchar *) noex ;
    extern int strkeyxfoldcmpr(cchar *,cchar *) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int strkeyxbasecmp(cchar *s1,cchar *s2) noex {
	return strkeyxbasecmpo(s1,s2) ;
    } /* end */
    local inline int strkeyxcasecmp(cchar *s1,cchar *s2) noex {
    	return strkeyxcasecmpo(s1,s2) ;
    } /* end */
    local inline int strkeyxfoldcmp(cchar *s1,cchar *s2) noex {
    	return strkeyxfoldcmpo(s1,s2) ;
    } /* end */
EXTERNC_end


#endif /* STRKEYCMP_INCLUDE */


