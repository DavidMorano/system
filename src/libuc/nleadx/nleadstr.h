/* nleadstr HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* match on the leading part of a string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	NLEADSTR_INCLUDE
#define	NLEADSTR_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern int nleadbasestr(cchar *,cchar *,int) noex ;
    extern int nleadcasestr(cchar *,cchar *,int) noex ;
    extern int nleadfoldstr(cchar *,cchar *,int) noex ;
EXTERNC_end

EXTERNC_beg
    local inline int nleadstr(cchar *bs,cchar *sp,int sl) noex {
	return nleadbasestr(bs,sp,sl) ;
    } /* end */
EXTERNC_end

#ifdef	__cplusplus
    inline int nleadstr(cchar *bs,cchar *sp) noex {
	return nleadbasestr(bs,sp,-1) ;
    } /* end */
#endif /* __cplusplus */


#endif /* NLEADSTR_INCLUDE */


