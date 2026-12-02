/* usys_stpcpyn HEADER */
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
	stpcpyn

	Description:
	Copy a number of byyes of a string (from a srouce) to a
	destination buffer.

	Synopsis:
	char *stpcpyn(char *dbuf,cchar *sp,int n) noex

	Arguments:
	dbuf		destination buffer pointer
	sp		source c-string pointer
	n		number of bytes to copy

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

#ifndef	USYSSTPCPYN_INCLUDE
#define	USYSSTPCPYN_INCLUDE


#include	<envstandards.h>	/* MUST be ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_begin
    extern char *stpcpyn(char *,ccharp,int) noex ;
EXTERNC_end


#endif /* USYSSTPCPYN_INCLUDE */


