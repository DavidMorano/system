/* usys_stpcpy HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* string-copy variant */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	stpcpy

	Description:
	These are extensions to the standard C-lamguage library
	subroutine |stpcpy(3c)|.

	Synopsis:
	char *stpcpy(char *dbuf,cchar *sp ...) noex

	Arguments:
	dbuf		destination buffer pointer
	sp		source c-string pointer

	Returns:
	-		pointer to the last byte in the destination buffer

	Notes:
	I hate these stupid interfaces that feature the 'size_t' type.
	That type is:
	a) bigger than necessary (how many c-strings are over 4G-Bytes?)
	b) is unsigned, so given a special value (as negative) is not
	possible.
	Gag!

*******************************************************************************/

#ifndef	USYSSTPCPY_INCLUDE
#define	USYSSTPCPY_INCLUDE


#include	<envstandards.h>	/* MUST be ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */

#include	<usys_stpcpyn.h>


EXTERNC_begin
    extern char *usys_stpcpy(char *,int,...) noex ;
EXTERNC_end

EXTERNC_begin
    extern char *stpcpy1(char *,cc *) noex ;
    extern char *stpcpy2(char *,cc *,cc *) noex ;
    extern char *stpcpy3(char *,cc *,cc *,cc *) noex ;
    extern char *stpcpy4(char *,cc *,cc *,cc *,cc *) noex ;
    extern char *stpcpy5(char *,cc *,cc *,cc *,cc *,cc *) noex ;
    extern char *stpcpy6(char *,cc *,cc *,cc *,cc *,cc *,cc *) noex ;
EXTERNC_end

#ifdef	__cplusplus
    template<typename ... Args>
    inline char *stpcpy(char *dp,Args ... args) noex {
	cint	na = npack(Args) ;
	return usys_stpcpy(dp,na,args ...) ;
    } /* end subroutine */
#endif /* __cplusplus */


#endif /* USYSSTPCPY_INCLUDE */


