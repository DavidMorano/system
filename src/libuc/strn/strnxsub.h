/* strnxsub HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* find a substring withint a given counted c-string */
/* version %I% last-modified %G% */


/* revision history:

	= 1999-06-08, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1999 David A­D­ Morano.  All rights reserved. */

#ifndef	STRNXSUB_INCLUDE
#define	STRNXSUB_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern charp strnosubbc(cchar *,int,cchar *) noex ;
    extern charp strnrsubbc(cchar *,int,cchar *) noex ;
    extern charp strnosubic(cchar *,int,cchar *) noex ;
    extern charp strnrsubic(cchar *,int,cchar *) noex ;
    extern charp strnosubfc(cchar *,int,cchar *) noex ;
    extern charp strnrsubfc(cchar *,int,cchar *) noex ;
EXTERNC_end


#endif /* STRNXSUB_INCLUDE */


