/* vstrkeycmp HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* v-string key-comparison functions */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	VSTRKEYCMP_INCLUDE
#define	VSTRKEYCMP_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<vstrorders.h>		/* LIBU */


EXTERNC_beg
    extern int	vstrkeybasecmp(cchar **,cchar **) noex ;
    extern int	vstrkeycasecmp(cchar **,cchar **) noex ;
    extern int	vstrkeyfoldcmp(cchar **,cchar **) noex ;
EXTERNC_end

EXTERNC_beg
    extern int	vstrkeybasecmpx(cchar **,cchar **,vstrorders) noex ;
    extern int	vstrkeycasecmpx(cchar **,cchar **,vstrorders) noex ;
    extern int	vstrkeyfoldcmpx(cchar **,cchar **,vstrorders) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int vstrkeycmp(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeybasecmp(s1pp,s2pp) ;
    } /* end */
    local inline int vstrkeycmpo(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeybasecmpx(s1pp,s2pp,vstrorder_obverse) ;
    } /* end */
    local inline int vstrkeycmpr(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeybasecmpx(s1pp,s2pp,vstrorder_reverse) ;
    } /* end */
EXTERNC_end

EXTERNC_beg
    local inline int vstrkeybasecmpo(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeybasecmpx(s1pp,s2pp,vstrorder_obverse) ;
    } /* end */
    local inline int vstrkeybasecmpr(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeybasecmpx(s1pp,s2pp,vstrorder_reverse) ;
    } /* end */
EXTERNC_end

EXTERNC_beg
    local inline int vstrkeycasecmpo(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeycasecmpx(s1pp,s2pp,vstrorder_obverse) ;
    } /* end */
    local inline int vstrkeycasecmpr(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeycasecmpx(s1pp,s2pp,vstrorder_reverse) ;
    } /* end */
EXTERNC_end

EXTERNC_beg
    local inline int vstrkeyfoldcmpo(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeyfoldcmpx(s1pp,s2pp,vstrorder_obverse) ;
    } /* end */
    local inline int vstrkeyfoldcmpr(cchar **s1pp,cchar **s2pp) noex {
	return vstrkeyfoldcmpx(s1pp,s2pp,vstrorder_reverse) ;
    } /* end */
EXTERNC_end


#endif /* VSTRKEYCMP_INCLUDE */


